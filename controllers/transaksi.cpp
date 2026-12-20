#include "../headers/transaksi.h"
#include "../headers/haversine.h"
#include <iomanip>
#include <iostream>

using namespace std;

/* 
   I.S. parent dan node transaksi terdefinisi
   F.S. Menyisipkan node transaksi ke akhir jalur JenisPengiriman (nextJenis)
*/
static void SisipkanKeJalurJenis(JenisPengiriman *parent, Transaksi *node) {
  node->nextJenis = nullptr;
  if (parent->firstTransaksi == nullptr) {
    parent->firstTransaksi = node;
  } else {
    Transaksi *curr = parent->firstTransaksi;
    while (curr->nextJenis != nullptr) {
      curr = curr->nextJenis;
    }
    curr->nextJenis = node;
  }
}

/* 
   I.S. parent dan node transaksi terdefinisi
   F.S. Menyisipkan node transaksi ke akhir jalur Kurir (nextKurir)
*/
static void SisipkanKeJalurKurir(Kurir *parent, Transaksi *node) {
  node->nextKurir = nullptr;
  if (parent->firstTransaksi == nullptr) {
    parent->firstTransaksi = node;
  } else {
    Transaksi *curr = parent->firstTransaksi;
    while (curr->nextKurir != nullptr) {
      curr = curr->nextKurir;
    }
    curr->nextKurir = node;
  }
}

/* 
   I.S. parent dan target transaksi terdefinisi
   F.S. Melepaskan node transaksi dari jalur JenisPengiriman (nextJenis) tanpa menghapus node
*/
static void LepasDariJalurJenis(JenisPengiriman *parent, Transaksi *target) {
  if (parent == nullptr || target == nullptr) {
    return;
  }
  Transaksi *curr = parent->firstTransaksi;
  Transaksi *prev = nullptr;
  bool found = false;

  while (curr != nullptr && !found) {
    if (curr == target) {
      found = true;
    } else {
      prev = curr;
      curr = curr->nextJenis;
    }
  }

  if (found) {
    if (prev == nullptr) {
      parent->firstTransaksi = target->nextJenis;
    } else {
      prev->nextJenis = target->nextJenis;
    }
    target->nextJenis = nullptr;
  }
}

/* 
   I.S. parent dan target transaksi terdefinisi
   F.S. Melepaskan node transaksi dari jalur Kurir (nextKurir) tanpa menghapus node
*/
static void LepasDariJalurKurir(Kurir *parent, Transaksi *target) {
  if (parent == nullptr || target == nullptr) {
    return;
  }
  Transaksi *curr = parent->firstTransaksi;
  Transaksi *prev = nullptr;
  bool found = false;

  while (curr != nullptr && !found) {
    if (curr == target) {
      found = true;
    } else {
      prev = curr;
      curr = curr->nextKurir;
    }
  }

  if (found) {
    if (prev == nullptr) {
      parent->firstTransaksi = target->nextKurir;
    } else {
      prev->nextKurir = target->nextKurir;
    }
    target->nextKurir = nullptr;
  }
}

/* 
   I.S. pointer transaksi t, namaJenisPengiriman, dan namaKurir terdefinisi
   F.S. Mencetak detail satu node transaksi ke layar
*/
static void CetakDetailTransaksi(Transaksi *t, string namaJenisPengiriman,
                                 string namaKurir) {
  cout << fixed << setprecision(6);
  cout << "ID Transaksi     : " << t->id << endl;
  cout << "Nama Pelanggan   : " << t->namaPelanggan << endl;
  cout << "Latitude         : " << t->latitude << endl;
  cout << "Longitude        : " << t->longitude << endl;
  cout << "Jenis Pengiriman : " << namaJenisPengiriman
       << " (ID: " << t->jenisPengirimanId << ")" << endl;
  cout << "Kurir            : " << namaKurir << " (ID: " << t->kurirId << ")"
       << endl;
  cout << "====================================" << endl;
}

/* 
   I.S. Terdefinisi latitude dan longitude
   F.S. Mengembalikan true jika latitude dalam [-90, 90] dan longitude dalam [-180, 180]
*/
bool ValidasiKoordinat(double latitude, double longitude) {
  return (latitude >= -90.0 && latitude <= 90.0 && longitude >= -180.0 &&
          longitude <= 180.0);
}

/* 
   I.S. listJP, listKurir, data transaksi, dan nextId terdefinisi
   F.S. Satu node transaksi dibuat dan dihubungkan ke kedua jalur MLL (nextJenis & nextKurir)
*/
int TambahTransaksi(ListJenisPengiriman &listJP, ListKurir &listKurir,
                    string namaPelanggan, double latitude, double longitude,
                    int jenisPengirimanId, int kurirId, int &nextId) {
  if (!ValidasiKoordinat(latitude, longitude)) {
    return -1;
  }

  JenisPengiriman *jp = CariJenisPengirimanByID(listJP, jenisPengirimanId);
  if (jp == nullptr) {
    return -1;
  }

  Kurir *kurir = CariKurirByID(listKurir, kurirId);
  if (kurir == nullptr) {
    return -1;
  }

  int maxId = 0;
  JenisPengiriman *currJP = listJP.head;
  while (currJP != nullptr) {
    Transaksi *currT = currJP->firstTransaksi;
    while (currT != nullptr) {
      if (currT->id > maxId) {
        maxId = currT->id;
      }
      currT = currT->nextJenis;
    }
    currJP = currJP->next;
  }

  int id = (nextId > maxId) ? nextId : (maxId + 1);
  nextId = id + 1;

  Transaksi *baru = new Transaksi{id,
                                  namaPelanggan,
                                  latitude,
                                  longitude,
                                  jenisPengirimanId,
                                  kurirId,
                                  nullptr,
                                  nullptr};

  SisipkanKeJalurJenis(jp, baru);
  SisipkanKeJalurKurir(kurir, baru);
  return id;
}

/* 
   I.S. listJP, listKurir, id, dan data transaksi terdefinisi
   F.S. Satu node transaksi dibuat dan dihubungkan ke kedua jalur MLL (nextJenis & nextKurir)
*/
bool TambahTransaksiDenganID(ListJenisPengiriman &listJP, ListKurir &listKurir,
                             int id, string namaPelanggan, double latitude,
                             double longitude, int jenisPengirimanId,
                             int kurirId) {
  if (id <= 0 || CariTransaksiByID(listJP, id) != nullptr) {
    return false;
  }

  if (!ValidasiKoordinat(latitude, longitude)) {
    return false;
  }

  JenisPengiriman *jp = CariJenisPengirimanByID(listJP, jenisPengirimanId);
  if (jp == nullptr) {
    return false;
  }

  Kurir *kurir = CariKurirByID(listKurir, kurirId);
  if (kurir == nullptr) {
    return false;
  }

  Transaksi *baru = new Transaksi{id,
                                  namaPelanggan,
                                  latitude,
                                  longitude,
                                  jenisPengirimanId,
                                  kurirId,
                                  nullptr,
                                  nullptr};

  SisipkanKeJalurJenis(jp, baru);
  SisipkanKeJalurKurir(kurir, baru);
  return true;
}

/* 
   I.S. listJP dan id terdefinisi
   F.S. Mengembalikan pointer ke transaksi dengan id yang dicari, atau nullptr jika tidak ditemukan
*/
Transaksi *CariTransaksiByID(ListJenisPengiriman listJP, int id) {
  JenisPengiriman *currJP = listJP.head;
  Transaksi *found = nullptr;

  while (currJP != nullptr && found == nullptr) {
    Transaksi *currT = currJP->firstTransaksi;
    while (currT != nullptr && found == nullptr) {
      if (currT->id == id) {
        found = currT;
      } else {
        currT = currT->nextJenis;
      }
    }
    currJP = currJP->next;
  }

  return found;
}

/* 
   I.S. listJP dan namaPelanggan terdefinisi
   F.S. Mengembalikan pointer ke transaksi pertama dengan namaPelanggan yang dicari, atau nullptr
*/
Transaksi *CariTransaksiByNama(ListJenisPengiriman listJP,
                               string namaPelanggan) {
  JenisPengiriman *currJP = listJP.head;
  Transaksi *found = nullptr;

  while (currJP != nullptr && found == nullptr) {
    Transaksi *currT = currJP->firstTransaksi;
    while (currT != nullptr && found == nullptr) {
      if (currT->namaPelanggan == namaPelanggan) {
        found = currT;
      } else {
        currT = currT->nextJenis;
      }
    }
    currJP = currJP->next;
  }

  return found;
}

/* 
   I.S. listJP, listKurir, dan namaPelanggan terdefinisi
   F.S. Menampilkan seluruh transaksi yang memiliki namaPelanggan tersebut
*/
void TampilCariTransaksiByNama(ListJenisPengiriman listJP, ListKurir listKurir,
                               string namaPelanggan) {
  JenisPengiriman *currJP = listJP.head;
  bool ada = false;

  while (currJP != nullptr) {
    Transaksi *currT = currJP->firstTransaksi;
    while (currT != nullptr) {
      if (currT->namaPelanggan == namaPelanggan) {
        if (!ada) {
          cout << endl << "====================================" << endl;
          cout << "HASIL PENCARIAN TRANSAKSI" << endl;
          cout << "====================================" << endl;
          ada = true;
        }
        Kurir *kurir = CariKurirByID(listKurir, currT->kurirId);
        string namaKurir =
            (kurir != nullptr) ? kurir->nama : "(Kurir Tidak Ditemukan)";
        CetakDetailTransaksi(currT, currJP->nama, namaKurir);
      }
      currT = currT->nextJenis;
    }
    currJP = currJP->next;
  }

  if (!ada) {
    cout << endl
         << "Transaksi dengan nama pelanggan \"" << namaPelanggan
         << "\" tidak ditemukan!" << endl;
  }
}

/* 
   I.S. listJP dan listKurir terdefinisi
   F.S. Menampilkan seluruh transaksi dari semua jenis pengiriman
*/
void TampilTransaksi(ListJenisPengiriman listJP, ListKurir listKurir) {
  JenisPengiriman *currJP = listJP.head;
  bool ada = false;

  while (currJP != nullptr) {
    Transaksi *currT = currJP->firstTransaksi;
    while (currT != nullptr) {
      if (!ada) {
        cout << endl << "====================================" << endl;
        cout << "DAFTAR SELURUH TRANSAKSI" << endl;
        cout << "====================================" << endl;
        ada = true;
      }
      Kurir *kurir = CariKurirByID(listKurir, currT->kurirId);
      string namaKurir =
          (kurir != nullptr) ? kurir->nama : "(Kurir Tidak Ditemukan)";
      CetakDetailTransaksi(currT, currJP->nama, namaKurir);
      currT = currT->nextJenis;
    }
    currJP = currJP->next;
  }

  if (!ada) {
    cout << endl << "Belum ada transaksi yang terdaftar!" << endl;
  }
}

/* 
   I.S. listJP, listKurir, dan jenisPengirimanId terdefinisi
   F.S. Menampilkan transaksi pada jalur nextJenis milik JenisPengiriman yang dipilih
*/
void TampilTransaksiByJenisPengiriman(ListJenisPengiriman listJP,
                                      ListKurir listKurir,
                                      int jenisPengirimanId) {
  JenisPengiriman *jp = CariJenisPengirimanByID(listJP, jenisPengirimanId);
  if (jp == nullptr) {
    cout << endl
         << "Jenis pengiriman dengan ID " << jenisPengirimanId
         << " tidak ditemukan!" << endl;
    return;
  }

  if (jp->firstTransaksi == nullptr) {
    cout << endl
         << "Belum ada transaksi untuk jenis pengiriman \"" << jp->nama
         << "\"!" << endl;
    return;
  }

  cout << endl << "====================================" << endl;
  cout << "TRANSAKSI - " << jp->nama << endl;
  cout << "====================================" << endl;

  Transaksi *currT = jp->firstTransaksi;
  while (currT != nullptr) {
    Kurir *kurir = CariKurirByID(listKurir, currT->kurirId);
    string namaKurir =
        (kurir != nullptr) ? kurir->nama : "(Kurir Tidak Ditemukan)";
    CetakDetailTransaksi(currT, jp->nama, namaKurir);
    currT = currT->nextJenis;
  }
}

/* 
   I.S. listJP, listKurir, dan kurirId terdefinisi
   F.S. Menampilkan seluruh transaksi yang ditangani oleh Kurir melalui jalur nextKurir
*/
void TampilTransaksiByKurir(ListJenisPengiriman listJP, ListKurir listKurir,
                            int kurirId) {
  Kurir *kurir = CariKurirByID(listKurir, kurirId);
  if (kurir == nullptr) {
    cout << endl
         << "Kurir dengan ID " << kurirId << " tidak ditemukan!" << endl;
    return;
  }

  if (kurir->firstTransaksi == nullptr) {
    cout << endl
         << "Belum ada transaksi yang ditangani oleh kurir \"" << kurir->nama
         << "\"!" << endl;
    return;
  }

  cout << endl << "====================================" << endl;
  cout << "TRANSAKSI KURIR - " << kurir->nama << endl;
  cout << "====================================" << endl;

  Transaksi *currT = kurir->firstTransaksi;
  while (currT != nullptr) {
    JenisPengiriman *jp =
        CariJenisPengirimanByID(listJP, currT->jenisPengirimanId);
    string namaJP = (jp != nullptr) ? jp->nama : "(Jenis Tidak Ditemukan)";
    CetakDetailTransaksi(currT, namaJP, kurir->nama);
    currT = currT->nextKurir;
  }
}

/* 
   I.S. listJP, listKurir, id, dan data baru terdefinisi
   F.S. Data transaksi diperbarui. Jika jenisPengirimanId berubah, node dipindahkan pada jalur nextJenis.
        Jika kurirId berubah, node dipindahkan pada jalur nextKurir. Tidak membuat node baru.
*/
bool UbahTransaksi(ListJenisPengiriman &listJP, ListKurir &listKurir, int id,
                   string namaPelanggan, double latitude, double longitude,
                   int jenisPengirimanIdBaru, int kurirIdBaru) {
  if (!ValidasiKoordinat(latitude, longitude)) {
    return false;
  }

  JenisPengiriman *newJP =
      CariJenisPengirimanByID(listJP, jenisPengirimanIdBaru);
  if (newJP == nullptr) {
    return false;
  }

  Kurir *newKurir = CariKurirByID(listKurir, kurirIdBaru);
  if (newKurir == nullptr) {
    return false;
  }

  Transaksi *target = CariTransaksiByID(listJP, id);
  if (target == nullptr) {
    return false;
  }

  JenisPengiriman *oldJP =
      CariJenisPengirimanByID(listJP, target->jenisPengirimanId);
  Kurir *oldKurir = CariKurirByID(listKurir, target->kurirId);

  target->namaPelanggan = namaPelanggan;
  target->latitude = latitude;
  target->longitude = longitude;

  if (oldJP == nullptr || oldJP->id != newJP->id) {
    LepasDariJalurJenis(oldJP, target);
    target->jenisPengirimanId = newJP->id;
    SisipkanKeJalurJenis(newJP, target);
  }

  if (oldKurir == nullptr || oldKurir->id != newKurir->id) {
    LepasDariJalurKurir(oldKurir, target);
    target->kurirId = newKurir->id;
    SisipkanKeJalurKurir(newKurir, target);
  }

  return true;
}

/* 
   I.S. listJP, listKurir, dan id terdefinisi
   F.S. Jika ditemukan, node transaksi dilepas dari kedua jalur MLL (nextJenis & nextKurir)
        lalu didealokasi tepat satu kali.
*/
bool HapusTransaksi(ListJenisPengiriman &listJP, ListKurir &listKurir, int id) {
  Transaksi *target = CariTransaksiByID(listJP, id);
  if (target == nullptr) {
    return false;
  }

  JenisPengiriman *jp =
      CariJenisPengirimanByID(listJP, target->jenisPengirimanId);
  Kurir *kurir = CariKurirByID(listKurir, target->kurirId);

  LepasDariJalurJenis(jp, target);
  LepasDariJalurKurir(kurir, target);

  delete target;
  return true;
}

/* 
   I.S. Pointer jp terdefinisi
   F.S. Seluruh node transaksi pada jalur nextJenis milik jp didealokasi, jp->firstTransaksi = nullptr
*/
void ClearTransaksi(JenisPengiriman *jp) {
  if (jp == nullptr) {
    return;
  }

  Transaksi *curr = jp->firstTransaksi;
  while (curr != nullptr) {
    Transaksi *next = curr->nextJenis;
    delete curr;
    curr = next;
  }
  jp->firstTransaksi = nullptr;
}

/* 
   I.S. semuaTransaksi, ruteSementara, dikunjungi, index, total, koordinat gudang, dan jarakMinimum terdefinisi
   F.S. Mencari rute pengantaran paling efisien dengan Brute Force Open Route TSP secara rekursif
*/
static void CariRuteOptimal(Transaksi *semuaTransaksi[],
                            Transaksi *ruteSementara[], bool dikunjungi[],
                            int index, int total, double latGudang,
                            double lonGudang, Transaksi *ruteTerbaik[],
                            double &jarakMinimum) {
  if (index == total) {
    double totalJarak = 0.0;
    double latSebelumnya = latGudang;
    double lonSebelumnya = lonGudang;

    int i = 0;
    while (i < total) {
      totalJarak += Haversine(latSebelumnya, lonSebelumnya,
                              ruteSementara[i]->latitude,
                              ruteSementara[i]->longitude);
      latSebelumnya = ruteSementara[i]->latitude;
      lonSebelumnya = ruteSementara[i]->longitude;
      i++;
    }

    if (totalJarak < jarakMinimum) {
      jarakMinimum = totalJarak;
      int j = 0;
      while (j < total) {
        ruteTerbaik[j] = ruteSementara[j];
        j++;
      }
    }
    return;
  }

  int k = 0;
  while (k < total) {
    if (!dikunjungi[k]) {
      dikunjungi[k] = true;
      ruteSementara[index] = semuaTransaksi[k];
      CariRuteOptimal(semuaTransaksi, ruteSementara, dikunjungi, index + 1,
                      total, latGudang, lonGudang, ruteTerbaik, jarakMinimum);
      dikunjungi[k] = false;
    }
    k++;
  }
}

/* 
   I.S. Pointer kurir, warehouseLat, dan warehouseLon terdefinisi
   F.S. Menjalankan optimasi rute Brute Force (Open Route) untuk transaksi milik kurir
        melalui jalur Kurir.firstTransaksi -> nextKurir dan menampilkan hasil optimasi.
*/
void OptimasiRuteKurir(Kurir *kurir, double warehouseLat, double warehouseLon) {
  if (kurir == nullptr) {
    cout << endl << "Kurir tidak valid!" << endl;
    return;
  }

  if (!ValidasiKoordinat(warehouseLat, warehouseLon)) {
    cout << endl
         << "Koordinat gudang tidak valid (" << warehouseLat << ", "
         << warehouseLon << ")! Silakan perbaiki di Pengaturan Lokasi Gudang."
         << endl;
    return;
  }

  int total = 0;
  Transaksi *curr = kurir->firstTransaksi;
  while (curr != nullptr) {
    if (!ValidasiKoordinat(curr->latitude, curr->longitude)) {
      cout << endl
           << "Optimasi dibatalkan! Transaksi ID " << curr->id << " ("
           << curr->namaPelanggan << ") memiliki koordinat tidak valid ("
           << curr->latitude << ", " << curr->longitude << ")." << endl;
      return;
    }
    total++;
    curr = curr->nextKurir;
  }

  if (total == 0) {
    cout << endl
         << "Kurir \"" << kurir->nama << "\" belum memiliki transaksi." << endl;
    return;
  }

  const int MAX_BRUTE_FORCE = 10;
  if (total > MAX_BRUTE_FORCE) {
    cout << endl
         << "Peringatan: Kurir \"" << kurir->nama << "\" memiliki " << total
         << " transaksi." << endl;
    cout << "Algoritma Brute Force memiliki kompleksitas O(n!) sehingga "
            "dibatasi maksimal "
         << MAX_BRUTE_FORCE << " tujuan agar program tidak hang." << endl;
    cout << "Silakan kurangi atau bagi transaksi kurir terlebih dahulu."
         << endl;
    return;
  }

  Transaksi **semuaTransaksi = new Transaksi *[total];
  Transaksi **ruteSementara = new Transaksi *[total];
  Transaksi **ruteTerbaik = new Transaksi *[total];
  bool *dikunjungi = new bool[total];

  curr = kurir->firstTransaksi;
  int idx = 0;
  while (curr != nullptr) {
    semuaTransaksi[idx] = curr;
    ruteSementara[idx] = nullptr;
    ruteTerbaik[idx] = nullptr;
    dikunjungi[idx] = false;
    idx++;
    curr = curr->nextKurir;
  }

  double jarakMinimum = 1e18;
  if (total == 1) {
    ruteTerbaik[0] = semuaTransaksi[0];
    jarakMinimum = Haversine(warehouseLat, warehouseLon,
                             semuaTransaksi[0]->latitude,
                             semuaTransaksi[0]->longitude);
  } else {
    CariRuteOptimal(semuaTransaksi, ruteSementara, dikunjungi, 0, total,
                    warehouseLat, warehouseLon, ruteTerbaik, jarakMinimum);
  }

  cout << endl << "========================================" << endl;
  cout << "             HASIL OPTIMASI" << endl;
  cout << "========================================" << endl << endl;
  cout << fixed << setprecision(6);
  cout << "Kurir       : " << kurir->nama << endl;
  cout << "Titik Awal  : Gudang Utama (" << warehouseLat << ", "
       << warehouseLon << ")" << endl
       << endl;
  cout << "Urutan Pengiriman:" << endl << endl;

  int j = 0;
  while (j < total) {
    cout << fixed << setprecision(6);
    cout << j + 1 << ". " << ruteTerbaik[j]->namaPelanggan
         << " (TRX-" << ruteTerbaik[j]->id << ")" << endl;
    cout << "   Koordinat: " << ruteTerbaik[j]->latitude << ", "
         << ruteTerbaik[j]->longitude << endl;
    cout << "   Maps     : https://www.google.com/maps?q="
         << ruteTerbaik[j]->latitude << "," << ruteTerbaik[j]->longitude
         << endl
         << endl;
    j++;
  }

  cout << fixed << setprecision(2);
  cout << "----------------------------------------" << endl;
  cout << "Total Jarak : " << jarakMinimum << " KM" << endl;
  cout << "Titik Akhir : " << ruteTerbaik[total - 1]->namaPelanggan << endl;
  cout << "----------------------------------------" << endl;

  delete[] semuaTransaksi;
  delete[] ruteSementara;
  delete[] ruteTerbaik;
  delete[] dikunjungi;
}
