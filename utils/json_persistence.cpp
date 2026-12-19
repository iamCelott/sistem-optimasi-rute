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

static void SkipWhitespace(const string &s, size_t &pos) {
  while (pos < s.length() && (s[pos] == ' ' || s[pos] == '\t' ||
                              s[pos] == '\n' || s[pos] == '\r')) {
    pos++;
  }
}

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
    while (pos < s.length()) {
      char ch = s[pos];
      if (ch == '"' && (pos == 0 || s[pos - 1] != '\\')) {
        inStr = !inStr;
      } else if (!inStr) {
        if (ch == openChar) {
          depth++;
        } else if (ch == closeChar) {
          depth--;
          if (depth == 0) {
            pos++;
            return true;
          }
        }
      }
      pos++;
    }
    return false;
  } else {
    while (pos < s.length() && s[pos] != ',' && s[pos] != '}' &&
           s[pos] != ']' && s[pos] != ' ' && s[pos] != '\n' &&
           s[pos] != '\r' && s[pos] != '\t') {
      pos++;
    }
    return true;
  }
}

static bool ParseWarehouseObject(const string &s, size_t &pos,
                                 double &latOut, double &lonOut,
                                 bool &gotLat, bool &gotLon) {
  SkipWhitespace(s, pos);
  if (pos >= s.length() || s[pos] != '{') {
    return false;
  }
  pos++;

  while (pos < s.length()) {
    SkipWhitespace(s, pos);
    if (pos < s.length() && s[pos] == '}') {
      pos++;
      return true;
    }

    string key;
    if (!ParseJsonString(s, pos, key)) {
      return false;
    }
    SkipWhitespace(s, pos);
    if (pos >= s.length() || s[pos] != ':') {
      return false;
    }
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
        return false;
      }
    }

    SkipWhitespace(s, pos);
    if (pos < s.length() && s[pos] == ',') {
      pos++;
    }
  }
  return false;
}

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

  while (pos < content.length()) {
    SkipWhitespace(content, pos);
    if (pos < content.length() && content[pos] == '}') {
      pos++;
      if (gotLat && gotLon && ValidasiKoordinat(lat, lon)) {
        warehouse.latitude = lat;
        warehouse.longitude = lon;
        return true;
      }
      cout << "[Peringatan] Koordinat gudang di config.json tidak lengkap "
              "atau tidak valid."
           << endl;
      return false;
    }

    string key;
    if (!ParseJsonString(content, pos, key)) {
      cout << "[Peringatan] Gagal membaca key pada config.json." << endl;
      return false;
    }

    SkipWhitespace(content, pos);
    if (pos >= content.length() || content[pos] != ':') {
      cout << "[Peringatan] Format JSON pada config.json rusak." << endl;
      return false;
    }
    pos++;

    if (key == "warehouse") {
      if (!ParseWarehouseObject(content, pos, lat, lon, gotLat, gotLon)) {
        cout << "[Peringatan] Objek warehouse pada config.json rusak."
             << endl;
        return false;
      }
    } else {
      if (!SkipJsonValue(content, pos)) {
        return false;
      }
    }

    SkipWhitespace(content, pos);
    if (pos < content.length() && content[pos] == ',') {
      pos++;
    }
  }

  return false;
}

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

  while (pos < content.length()) {
    SkipWhitespace(content, pos);
    if (pos < content.length() && content[pos] == ']') {
      pos++;
      return true;
    }
    if (pos >= content.length() || content[pos] != '{') {
      cout << "[Peringatan] Data objek di jenis_pengiriman.json rusak."
           << endl;
      return true;
    }
    pos++;

    int id = 0;
    string nama = "";
    bool objDone = false;

    while (pos < content.length() && !objDone) {
      SkipWhitespace(content, pos);
      if (pos < content.length() && content[pos] == '}') {
        pos++;
        objDone = true;
      } else {
        string key;
        if (!ParseJsonString(content, pos, key)) {
          cout << "[Peringatan] JSON key rusak di jenis_pengiriman.json."
               << endl;
          return true;
        }
        SkipWhitespace(content, pos);
        if (pos >= content.length() || content[pos] != ':') {
          cout << "[Peringatan] JSON syntax rusak di jenis_pengiriman.json."
               << endl;
          return true;
        }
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

    if (id > 0 && !nama.empty()) {
      TambahJenisPengirimanDenganID(listJP, id, nama);
    }

    SkipWhitespace(content, pos);
    if (pos < content.length() && content[pos] == ',') {
      pos++;
    }
  }

  return true;
}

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

  while (pos < content.length()) {
    SkipWhitespace(content, pos);
    if (pos < content.length() && content[pos] == ']') {
      pos++;
      return true;
    }
    if (pos >= content.length() || content[pos] != '{') {
      cout << "[Peringatan] Data objek di kurir.json rusak." << endl;
      return false;
    }
    pos++;

    int id = 0;
    string nama = "";
    string nomorTelepon = "";
    bool objDone = false;

    while (pos < content.length() && !objDone) {
      SkipWhitespace(content, pos);
      if (pos < content.length() && content[pos] == '}') {
        pos++;
        objDone = true;
      } else {
        string key;
        if (!ParseJsonString(content, pos, key)) {
          cout << "[Peringatan] JSON key rusak di kurir.json." << endl;
          return false;
        }
        SkipWhitespace(content, pos);
        if (pos >= content.length() || content[pos] != ':') {
          cout << "[Peringatan] JSON syntax rusak di kurir.json." << endl;
          return false;
        }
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

    if (id > 0 && !nama.empty()) {
      TambahKurirDenganID(listKurir, id, nama, nomorTelepon);
    }

    SkipWhitespace(content, pos);
    if (pos < content.length() && content[pos] == ',') {
      pos++;
    }
  }

  return true;
}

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

  while (pos < content.length()) {
    SkipWhitespace(content, pos);
    if (pos < content.length() && content[pos] == ']') {
      pos++;
      return true;
    }
    if (pos >= content.length() || content[pos] != '{') {
      cout << "[Peringatan] Data objek di transaksi.json rusak." << endl;
      return false;
    }
    pos++;

    int id = 0;
    string namaPelanggan = "";
    double latitude = 0.0;
    double longitude = 0.0;
    int jenisPengirimanId = 0;
    int kurirId = 0;
    bool objDone = false;

    while (pos < content.length() && !objDone) {
      SkipWhitespace(content, pos);
      if (pos < content.length() && content[pos] == '}') {
        pos++;
        objDone = true;
      } else {
        string key;
        if (!ParseJsonString(content, pos, key)) {
          cout << "[Peringatan] JSON key rusak di transaksi.json." << endl;
          return false;
        }
        SkipWhitespace(content, pos);
        if (pos >= content.length() || content[pos] != ':') {
          cout << "[Peringatan] JSON syntax rusak di transaksi.json." << endl;
          return false;
        }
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

    if (id > 0 && !namaPelanggan.empty()) {
      if (!TambahTransaksiDenganID(listJP, listKurir, id, namaPelanggan,
                                   latitude, longitude, jenisPengirimanId,
                                   kurirId)) {
        cout << "[Peringatan] Transaksi ID " << id
             << " dilewati karena relasi/koordinat tidak valid atau duplikat."
             << endl;
      }
    }

    SkipWhitespace(content, pos);
    if (pos < content.length() && content[pos] == ',') {
      pos++;
    }
  }

  return true;
}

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
