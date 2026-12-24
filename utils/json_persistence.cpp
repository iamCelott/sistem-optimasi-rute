#include "../headers/json_persistence.h"
#include <filesystem>
#include <fstream>
#include <iomanip>
#include <iostream>
#include <sstream>

using namespace std;

/* 
   I.S. sembarang
   F.S. WarehouseConfig diinisialisasi dengan koordinat default yang aman
*/
void InitWarehouseConfig(WarehouseConfig &warehouse) {
  warehouse.latitude = -7.424;
  warehouse.longitude = 109.239;
}

/* 
   I.S. sembarang
   F.S. IdCounters diinisialisasi dengan nilai awal 1
*/
void InitIdCounters(IdCounters &counters) {
  counters.nextJenisPengirimanId = 1;
  counters.nextKurirId = 1;
  counters.nextTransaksiId = 1;
}

/* 
   I.S. path terdefinisi
   F.S. Mengembalikan isi file sebagai string; exists bernilai true jika file berhasil dibuka, false jika tidak
*/
static string ReadFileContent(const string &path, bool &exists) {
  ifstream file(path);
  if (!file.is_open()) {
    exists = false;
    return "";
  }
  exists = true;
  stringstream buffer;
  buffer << file.rdbuf();
  return buffer.str();
}

/* 
   I.S. input string terdefinisi
   F.S. Mengembalikan string yang karakter khususnya sudah di-escape untuk format JSON
*/
static string EscapeJson(const string &input) {
  string out = "";
  for (size_t i = 0; i < input.length(); i++) {
    char c = input[i];
    if (c == '"') {
      out += "\\\"";
    } else if (c == '\\') {
      out += "\\\\";
    } else if (c == '\b') {
      out += "\\b";
    } else if (c == '\f') {
      out += "\\f";
    } else if (c == '\n') {
      out += "\\n";
    } else if (c == '\r') {
      out += "\\r";
    } else if (c == '\t') {
      out += "\\t";
    } else {
      out += c;
    }
  }
  return out;
}

/* 
   I.S. string s dan indeks pos terdefinisi
   F.S. pos digeser melewati karakter spasi, tab, newline, atau carriage return
*/
static void SkipWhitespace(const string &s, size_t &pos) {
  while (pos < s.length() && (s[pos] == ' ' || s[pos] == '\t' ||
                              s[pos] == '\n' || s[pos] == '\r')) {
    pos++;
  }
}

/* 
   I.S. string s dan indeks pos terdefinisi
   F.S. Jika token pada pos adalah string JSON valid, hasilnya disimpan di out, pos digeser, dan mengembalikan true
*/
static bool ParseJsonString(const string &s, size_t &pos, string &out) {
  SkipWhitespace(s, pos);
  if (pos >= s.length() || s[pos] != '"') {
    return false;
  }
  pos++;

  out = "";
  bool closed = false;
  while (pos < s.length() && !closed) {
    char c = s[pos];
    if (c == '"') {
      closed = true;
      pos++;
    } else if (c == '\\' && pos + 1 < s.length()) {
      pos++;
      char esc = s[pos];
      if (esc == '"' || esc == '\\' || esc == '/') {
        out += esc;
      } else if (esc == 'b') {
        out += '\b';
      } else if (esc == 'f') {
        out += '\f';
      } else if (esc == 'n') {
        out += '\n';
      } else if (esc == 'r') {
        out += '\r';
      } else if (esc == 't') {
        out += '\t';
      } else {
        out += esc;
      }
      pos++;
    } else {
      out += c;
      pos++;
    }
  }
  return closed;
}

/* 
   I.S. string s dan indeks pos terdefinisi
   F.S. Jika token angka JSON valid ditemukan, substring angka disimpan di rawNum dan mengembalikan true
*/
static bool ParseJsonNumber(const string &s, size_t &pos, string &rawNum) {
  SkipWhitespace(s, pos);
  size_t start = pos;
  if (pos < s.length() && s[pos] == '-') {
    pos++;
  }
  bool hasDigit = false;
  while (pos < s.length() &&
         ((s[pos] >= '0' && s[pos] <= '9') || s[pos] == '.' ||
          s[pos] == 'e' || s[pos] == 'E' || s[pos] == '+' || s[pos] == '-')) {
    if (s[pos] >= '0' && s[pos] <= '9') {
      hasDigit = true;
    }
    pos++;
  }
  if (!hasDigit) {
    return false;
  }
  rawNum = s.substr(start, pos - start);
  return true;
}

/* 
   I.S. string s dan indeks pos terdefinisi
   F.S. Mengonversi angka JSON pada pos menjadi integer ke dalam out, mengembalikan true jika berhasil
*/
static bool ParseJsonInt(const string &s, size_t &pos, int &out) {
  string raw;
  if (!ParseJsonNumber(s, pos, raw)) {
    return false;
  }
  try {
    out = stoi(raw);
    return true;
  } catch (...) {
    return false;
  }
}

/* 
   I.S. string s dan indeks pos terdefinisi
   F.S. Mengonversi angka JSON pada pos menjadi double ke dalam out, mengembalikan true jika berhasil
*/
static bool ParseJsonDouble(const string &s, size_t &pos, double &out) {
  string raw;
  if (!ParseJsonNumber(s, pos, raw)) {
    return false;
  }
  try {
    out = stod(raw);
    return true;
  } catch (...) {
    return false;
  }
}

/* 
   I.S. string s dan indeks pos terdefinisi
   F.S. Melewati satu nilai JSON apapun (string, objek, array, atau primitif) dan mengembalikan true jika valid
*/
static bool SkipJsonValue(const string &s, size_t &pos) {
  SkipWhitespace(s, pos);
  if (pos >= s.length()) {
    return false;
  }

  char c = s[pos];
  if (c == '"') {
    string dummy;
    return ParseJsonString(s, pos, dummy);
  } else if (c == '{' || c == '[') {
    char openChar = c;
    char closeChar = (c == '{') ? '}' : ']';
    int depth = 0;
    bool inStr = false;
    bool selesai = false;
    while (pos < s.length() && !selesai) {
      char ch = s[pos];
      if (ch == '"' && (pos == 0 || s[pos - 1] != '\\')) {
        inStr = !inStr;
      } else if (!inStr) {
        if (ch == openChar) {
          depth++;
        } else if (ch == closeChar) {
          depth--;
          if (depth == 0) {
            selesai = true;
          }
        }
      }
      pos++;
    }
    return selesai;
  } else {
    while (pos < s.length() && s[pos] != ',' && s[pos] != '}' &&
           s[pos] != ']' && s[pos] != ' ' && s[pos] != '\n' &&
           s[pos] != '\r' && s[pos] != '\t') {
      pos++;
    }
    return true;
  }
}

/* 
   I.S. string s dan indeks pos terdefinisi pada awal objek warehouse JSON
   F.S. Mengisi latOut, lonOut, gotLat, dan gotLon jika field ditemukan; mengembalikan true jika objek valid
*/
static bool ParseWarehouseObject(const string &s, size_t &pos,
                                 double &latOut, double &lonOut,
                                 bool &gotLat, bool &gotLon) {
  SkipWhitespace(s, pos);
  if (pos >= s.length() || s[pos] != '{') {
    return false;
  }
  pos++;

  bool selesai = false;
  bool valid = true;

  while (pos < s.length() && !selesai && valid) {
    SkipWhitespace(s, pos);
    if (pos < s.length() && s[pos] == '}') {
      pos++;
      selesai = true;
    } else {
      string key;
      if (!ParseJsonString(s, pos, key)) {
        valid = false;
      } else {
        SkipWhitespace(s, pos);
        if (pos >= s.length() || s[pos] != ':') {
          valid = false;
        } else {
          pos++;
          if (key == "latitude") {
            if (ParseJsonDouble(s, pos, latOut)) {
              gotLat = true;
            }
          } else if (key == "longitude") {
            if (ParseJsonDouble(s, pos, lonOut)) {
              gotLon = true;
            }
          } else {
            if (!SkipJsonValue(s, pos)) {
              valid = false;
            }
          }

          if (valid) {
            SkipWhitespace(s, pos);
            if (pos < s.length() && s[pos] == ',') {
              pos++;
            }
          }
        }
      }
    }
  }
  return selesai && valid;
}

/* 
   I.S. path file config.json dan warehouse terdefinisi
   F.S. Memuat koordinat gudang dari config.json ke warehouse; mengembalikan true jika berhasil dan valid
*/
static bool LoadWarehouseConfigFile(const string &path,
                                    WarehouseConfig &warehouse) {
  bool exists = false;
  string content = ReadFileContent(path, exists);
  if (!exists || content.empty()) {
    return false;
  }

  size_t pos = 0;
  SkipWhitespace(content, pos);
  if (pos >= content.length() || content[pos] != '{') {
    cout << "[Peringatan] Format config.json tidak valid." << endl;
    return false;
  }
  pos++;

  double lat = warehouse.latitude;
  double lon = warehouse.longitude;
  bool gotLat = false;
  bool gotLon = false;
  bool selesai = false;
  bool error = false;

  while (pos < content.length() && !selesai && !error) {
    SkipWhitespace(content, pos);
    if (pos < content.length() && content[pos] == '}') {
      pos++;
      selesai = true;
    } else {
      string key;
      if (!ParseJsonString(content, pos, key)) {
        cout << "[Peringatan] Gagal membaca key pada config.json." << endl;
        error = true;
      } else {
        SkipWhitespace(content, pos);
        if (pos >= content.length() || content[pos] != ':') {
          cout << "[Peringatan] Format JSON pada config.json rusak." << endl;
          error = true;
        } else {
          pos++;
          if (key == "warehouse") {
            if (!ParseWarehouseObject(content, pos, lat, lon, gotLat, gotLon)) {
              cout << "[Peringatan] Objek warehouse pada config.json rusak."
                   << endl;
              error = true;
            }
          } else {
            if (!SkipJsonValue(content, pos)) {
              error = true;
            }
          }

          if (!error) {
            SkipWhitespace(content, pos);
            if (pos < content.length() && content[pos] == ',') {
              pos++;
            }
          }
        }
      }
    }
  }

  if (selesai && !error && gotLat && gotLon && ValidasiKoordinat(lat, lon)) {
    warehouse.latitude = lat;
    warehouse.longitude = lon;
    return true;
  }

  if (!error) {
    cout << "[Peringatan] Koordinat gudang di config.json tidak lengkap "
            "atau tidak valid."
         << endl;
  }
  return false;
}

/* 
   I.S. path file jenis_pengiriman.json dan listJP terdefinisi
   F.S. Membaca data jenis pengiriman dari JSON dan memasukkannya ke listJP; mengembalikan true jika file ada
*/
static bool LoadJenisPengirimanFile(const string &path,
                                    ListJenisPengiriman &listJP) {
  bool exists = false;
  string content = ReadFileContent(path, exists);
  if (!exists) {
    return false;
  }
  if (content.empty()) {
    return true;
  }

  size_t pos = 0;
  SkipWhitespace(content, pos);
  if (pos >= content.length() || content[pos] != '[') {
    cout << "[Peringatan] Format jenis_pengiriman.json tidak valid." << endl;
    return true;
  }
  pos++;

  bool selesaiArray = false;
  bool error = false;

  while (pos < content.length() && !selesaiArray && !error) {
    SkipWhitespace(content, pos);
    if (pos < content.length() && content[pos] == ']') {
      pos++;
      selesaiArray = true;
    } else if (pos >= content.length() || content[pos] != '{') {
      cout << "[Peringatan] Data objek di jenis_pengiriman.json rusak."
           << endl;
      error = true;
    } else {
      pos++;

      int id = 0;
      string nama = "";
      bool objDone = false;

      while (pos < content.length() && !objDone && !error) {
        SkipWhitespace(content, pos);
        if (pos < content.length() && content[pos] == '}') {
          pos++;
          objDone = true;
        } else {
          string key;
          if (!ParseJsonString(content, pos, key)) {
            cout << "[Peringatan] JSON key rusak di jenis_pengiriman.json."
                 << endl;
            error = true;
          } else {
            SkipWhitespace(content, pos);
            if (pos >= content.length() || content[pos] != ':') {
              cout << "[Peringatan] JSON syntax rusak di jenis_pengiriman.json."
                   << endl;
              error = true;
            } else {
              pos++;
              if (key == "id") {
                ParseJsonInt(content, pos, id);
              } else if (key == "nama") {
                ParseJsonString(content, pos, nama);
              } else {
                SkipJsonValue(content, pos);
              }

              SkipWhitespace(content, pos);
              if (pos < content.length() && content[pos] == ',') {
                pos++;
              }
            }
          }
        }
      }

      if (!error && objDone && id > 0 && !nama.empty()) {
        TambahJenisPengirimanDenganID(listJP, id, nama);
      }

      if (!error) {
        SkipWhitespace(content, pos);
        if (pos < content.length() && content[pos] == ',') {
          pos++;
        }
      }
    }
  }

  return true;
}

/* 
   I.S. path file kurir.json dan listKurir terdefinisi
   F.S. Membaca data kurir dari JSON dan memasukkannya ke listKurir; mengembalikan true jika berhasil
*/
static bool LoadKurirFile(const string &path, ListKurir &listKurir) {
  bool exists = false;
  string content = ReadFileContent(path, exists);
  if (!exists || content.empty()) {
    return false;
  }

  size_t pos = 0;
  SkipWhitespace(content, pos);
  if (pos >= content.length() || content[pos] != '[') {
    cout << "[Peringatan] Format kurir.json tidak valid." << endl;
    return false;
  }
  pos++;

  bool selesaiArray = false;
  bool error = false;

  while (pos < content.length() && !selesaiArray && !error) {
    SkipWhitespace(content, pos);
    if (pos < content.length() && content[pos] == ']') {
      pos++;
      selesaiArray = true;
    } else if (pos >= content.length() || content[pos] != '{') {
      cout << "[Peringatan] Data objek di kurir.json rusak." << endl;
      error = true;
    } else {
      pos++;

      int id = 0;
      string nama = "";
      string nomorTelepon = "";
      bool objDone = false;

      while (pos < content.length() && !objDone && !error) {
        SkipWhitespace(content, pos);
        if (pos < content.length() && content[pos] == '}') {
          pos++;
          objDone = true;
        } else {
          string key;
          if (!ParseJsonString(content, pos, key)) {
            cout << "[Peringatan] JSON key rusak di kurir.json." << endl;
            error = true;
          } else {
            SkipWhitespace(content, pos);
            if (pos >= content.length() || content[pos] != ':') {
              cout << "[Peringatan] JSON syntax rusak di kurir.json." << endl;
              error = true;
            } else {
              pos++;
              if (key == "id") {
                ParseJsonInt(content, pos, id);
              } else if (key == "nama") {
                ParseJsonString(content, pos, nama);
              } else if (key == "nomorTelepon") {
                ParseJsonString(content, pos, nomorTelepon);
              } else {
                SkipJsonValue(content, pos);
              }

              SkipWhitespace(content, pos);
              if (pos < content.length() && content[pos] == ',') {
                pos++;
              }
            }
          }
        }
      }

      if (!error && objDone && id > 0 && !nama.empty()) {
        TambahKurirDenganID(listKurir, id, nama, nomorTelepon);
      }

      if (!error) {
        SkipWhitespace(content, pos);
        if (pos < content.length() && content[pos] == ',') {
          pos++;
        }
      }
    }
  }

  return !error && selesaiArray;
}

/* 
   I.S. path file transaksi.json, listJP, dan listKurir terdefinisi
   F.S. Membaca data transaksi dari JSON dan menghubungkannya ke jalur MLL pada listJP & listKurir
*/
static bool LoadTransaksiFile(const string &path, ListJenisPengiriman &listJP,
                              ListKurir &listKurir) {
  bool exists = false;
  string content = ReadFileContent(path, exists);
  if (!exists || content.empty()) {
    return false;
  }

  size_t pos = 0;
  SkipWhitespace(content, pos);
  if (pos >= content.length() || content[pos] != '[') {
    cout << "[Peringatan] Format transaksi.json tidak valid." << endl;
    return false;
  }
  pos++;

  bool selesaiArray = false;
  bool error = false;

  while (pos < content.length() && !selesaiArray && !error) {
    SkipWhitespace(content, pos);
    if (pos < content.length() && content[pos] == ']') {
      pos++;
      selesaiArray = true;
    } else if (pos >= content.length() || content[pos] != '{') {
      cout << "[Peringatan] Data objek di transaksi.json rusak." << endl;
      error = true;
    } else {
      pos++;

      int id = 0;
      string namaPelanggan = "";
      double latitude = 0.0;
      double longitude = 0.0;
      int jenisPengirimanId = 0;
      int kurirId = 0;
      bool objDone = false;

      while (pos < content.length() && !objDone && !error) {
        SkipWhitespace(content, pos);
        if (pos < content.length() && content[pos] == '}') {
          pos++;
          objDone = true;
        } else {
          string key;
          if (!ParseJsonString(content, pos, key)) {
            cout << "[Peringatan] JSON key rusak di transaksi.json." << endl;
            error = true;
          } else {
            SkipWhitespace(content, pos);
            if (pos >= content.length() || content[pos] != ':') {
              cout << "[Peringatan] JSON syntax rusak di transaksi.json." << endl;
              error = true;
            } else {
              pos++;
              if (key == "id") {
                ParseJsonInt(content, pos, id);
              } else if (key == "namaPelanggan") {
                ParseJsonString(content, pos, namaPelanggan);
              } else if (key == "latitude") {
                ParseJsonDouble(content, pos, latitude);
              } else if (key == "longitude") {
                ParseJsonDouble(content, pos, longitude);
              } else if (key == "jenisPengirimanId") {
                ParseJsonInt(content, pos, jenisPengirimanId);
              } else if (key == "kurirId") {
                ParseJsonInt(content, pos, kurirId);
              } else {
                SkipJsonValue(content, pos);
              }

              SkipWhitespace(content, pos);
              if (pos < content.length() && content[pos] == ',') {
                pos++;
              }
            }
          }
        }
      }

      if (!error && objDone && id > 0 && !namaPelanggan.empty()) {
        if (!TambahTransaksiDenganID(listJP, listKurir, id, namaPelanggan,
                                     latitude, longitude, jenisPengirimanId,
                                     kurirId)) {
          cout << "[Peringatan] Transaksi ID " << id
               << " dilewati karena relasi/koordinat tidak valid atau duplikat."
               << endl;
        }
      }

      if (!error) {
        SkipWhitespace(content, pos);
        if (pos < content.length() && content[pos] == ',') {
          pos++;
        }
      }
    }
  }

  return !error && selesaiArray;
}

/* 
   I.S. listJP, listKurir, dan counters terdefinisi
   F.S. Menghitung ulang nilai next ID pada counters berdasarkan ID terbesar + 1
*/
static void HitungUlangCounters(ListJenisPengiriman listJP, ListKurir listKurir,
                                IdCounters &counters) {
  int maxJP = 0;
  int maxTrans = 0;
  JenisPengiriman *currJP = listJP.head;
  while (currJP != nullptr) {
    if (currJP->id > maxJP) {
      maxJP = currJP->id;
    }
    Transaksi *currT = currJP->firstTransaksi;
    while (currT != nullptr) {
      if (currT->id > maxTrans) {
        maxTrans = currT->id;
      }
      currT = currT->nextJenis;
    }
    currJP = currJP->next;
  }

  int maxKurir = 0;
  Kurir *currK = listKurir.head;
  while (currK != nullptr) {
    if (currK->id > maxKurir) {
      maxKurir = currK->id;
    }
    currK = currK->next;
  }

  counters.nextJenisPengirimanId = maxJP + 1;
  counters.nextKurirId = maxKurir + 1;
  counters.nextTransaksiId = maxTrans + 1;
}

/* 
   I.S. listJP, listKurir, warehouse, dan counters terinisialisasi
   F.S. Memuat jenis_pengiriman.json, kurir.json, transaksi.json, dan config.json
        lalu menghitung ulang counter ID berdasarkan ID terbesar + 1.
*/
bool LoadAllData(ListJenisPengiriman &listJP, ListKurir &listKurir,
                 WarehouseConfig &warehouse, IdCounters &counters,
                 bool &configLoaded, const string &dataDir) {
  bool jpLoaded =
      LoadJenisPengirimanFile(dataDir + "/jenis_pengiriman.json", listJP);
  LoadKurirFile(dataDir + "/kurir.json", listKurir);
  LoadTransaksiFile(dataDir + "/transaksi.json", listJP, listKurir);
  configLoaded = LoadWarehouseConfigFile(dataDir + "/config.json", warehouse);

  HitungUlangCounters(listJP, listKurir, counters);
  return jpLoaded;
}

/* 
   I.S. warehouse terdefinisi
   F.S. Menyimpan lokasi gudang ke dataDir/config.json tanpa menyimpan counter ID
*/
bool SaveWarehouseConfig(WarehouseConfig warehouse, const string &dataDir) {
  try {
    filesystem::create_directories(dataDir);
  } catch (...) {
    return false;
  }

  ofstream out(dataDir + "/config.json");
  if (!out.is_open()) {
    return false;
  }

  out << fixed << setprecision(6);
  out << "{\n";
  out << "  \"warehouse\": {\n";
  out << "    \"latitude\": " << warehouse.latitude << ",\n";
  out << "    \"longitude\": " << warehouse.longitude << "\n";
  out << "  }\n";
  out << "}\n";
  return true;
}

/* 
   I.S. warehouse dan latitude baru terdefinisi
   F.S. Jika latitude valid [-90, 90], memperbarui warehouse.latitude dan menyimpan ke config.json
*/
bool UbahLatitudeGudang(WarehouseConfig &warehouse, double latitude,
                        const string &dataDir) {
  if (latitude < -90.0 || latitude > 90.0) {
    return false;
  }
  double oldLat = warehouse.latitude;
  warehouse.latitude = latitude;
  if (!SaveWarehouseConfig(warehouse, dataDir)) {
    warehouse.latitude = oldLat;
    return false;
  }
  return true;
}

/* 
   I.S. warehouse dan longitude baru terdefinisi
   F.S. Jika longitude valid [-180, 180], memperbarui warehouse.longitude dan menyimpan ke config.json
*/
bool UbahLongitudeGudang(WarehouseConfig &warehouse, double longitude,
                         const string &dataDir) {
  if (longitude < -180.0 || longitude > 180.0) {
    return false;
  }
  double oldLon = warehouse.longitude;
  warehouse.longitude = longitude;
  if (!SaveWarehouseConfig(warehouse, dataDir)) {
    warehouse.longitude = oldLon;
    return false;
  }
  return true;
}

/* 
   I.S. warehouse, latitude, dan longitude baru terdefinisi
   F.S. Jika keduanya valid, memperbarui koordinat gudang dan menyimpan ke config.json
*/
bool UbahKoordinatGudang(WarehouseConfig &warehouse, double latitude,
                         double longitude, const string &dataDir) {
  if (!ValidasiKoordinat(latitude, longitude)) {
    return false;
  }
  WarehouseConfig backup = warehouse;
  warehouse.latitude = latitude;
  warehouse.longitude = longitude;
  if (!SaveWarehouseConfig(warehouse, dataDir)) {
    warehouse = backup;
    return false;
  }
  return true;
}

/* 
   I.S. listJP, listKurir, dan warehouse terdefinisi
   F.S. Menyimpan seluruh data ke file JSON masing-masing tanpa menyimpan pointer
*/
bool SaveAllData(ListJenisPengiriman listJP, ListKurir listKurir,
                 WarehouseConfig warehouse, const string &dataDir) {
  try {
    filesystem::create_directories(dataDir);
  } catch (...) {
    return false;
  }

  // 1. Simpan jenis_pengiriman.json
  {
    ofstream out(dataDir + "/jenis_pengiriman.json");
    if (!out.is_open()) {
      return false;
    }
    out << "[\n";
    JenisPengiriman *curr = listJP.head;
    bool first = true;
    while (curr != nullptr) {
      if (!first) {
        out << ",\n";
      }
      first = false;
      out << "  {\n";
      out << "    \"id\": " << curr->id << ",\n";
      out << "    \"nama\": \"" << EscapeJson(curr->nama) << "\"\n";
      out << "  }";
      curr = curr->next;
    }
    out << "\n]\n";
  }

  // 2. Simpan kurir.json
  {
    ofstream out(dataDir + "/kurir.json");
    if (!out.is_open()) {
      return false;
    }
    out << "[\n";
    Kurir *curr = listKurir.head;
    bool first = true;
    while (curr != nullptr) {
      if (!first) {
        out << ",\n";
      }
      first = false;
      out << "  {\n";
      out << "    \"id\": " << curr->id << ",\n";
      out << "    \"nama\": \"" << EscapeJson(curr->nama) << "\",\n";
      out << "    \"nomorTelepon\": \"" << EscapeJson(curr->nomorTelepon)
          << "\"\n";
      out << "  }";
      curr = curr->next;
    }
    out << "\n]\n";
  }

  // 3. Simpan transaksi.json (tanpa pointer)
  {
    ofstream out(dataDir + "/transaksi.json");
    if (!out.is_open()) {
      return false;
    }
    out << fixed << setprecision(6);
    out << "[\n";
    JenisPengiriman *currJP = listJP.head;
    bool first = true;
    while (currJP != nullptr) {
      Transaksi *currT = currJP->firstTransaksi;
      while (currT != nullptr) {
        if (!first) {
          out << ",\n";
        }
        first = false;
        out << "  {\n";
        out << "    \"id\": " << currT->id << ",\n";
        out << "    \"namaPelanggan\": \"" << EscapeJson(currT->namaPelanggan)
            << "\",\n";
        out << "    \"latitude\": " << currT->latitude << ",\n";
        out << "    \"longitude\": " << currT->longitude << ",\n";
        out << "    \"jenisPengirimanId\": " << currT->jenisPengirimanId
            << ",\n";
        out << "    \"kurirId\": " << currT->kurirId << "\n";
        out << "  }";
        currT = currT->nextJenis;
      }
      currJP = currJP->next;
    }
    out << "\n]\n";
  }

  // 4. Simpan config.json (khusus warehouse)
  return SaveWarehouseConfig(warehouse, dataDir);
}
