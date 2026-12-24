#include "../headers/transaksi.h"
#include "../headers/haversine.h"
#include <iomanip>
#include <iostream>

using namespace std;

/*
   I.S. x terdefinisi
   F.S. Mengembalikan addressTransaksi hasil alokasi node baru dengan info = x
*/
addressTransaksi alokasiTransaksi(infotypeTransaksi x) {
  addressTransaksi P = new Transaksi;
  P->info = x;
  P->nextJenis = Nil;
  P->nextKurir = Nil;
  return P;
}

/*
   I.S. P terdefinisi
   F.S. Memori node transaksi yang ditunjuk P didealokasi dan P = Nil
*/
void dealokasiTransaksi(addressTransaksi &P) {
  delete P;
  P = Nil;
}

/*
   I.S. parent dan P terdefinisi
   F.S. Menyisipkan node P ke akhir jalur JenisPengiriman (nextJenis)
*/
void insertLastJenis(addressJP parent, addressTransaksi P) {
  P->nextJenis = Nil;
  if (parent->firstTransaksi == Nil) {
    parent->firstTransaksi = P;
  } else {
    addressTransaksi curr = parent->firstTransaksi;
    while (curr->nextJenis != Nil) {
      curr = curr->nextJenis;
    }
    curr->nextJenis = P;
  }
}

/*
   I.S. parent dan P terdefinisi
   F.S. Menyisipkan node P ke akhir jalur Kurir (nextKurir)
*/
void insertLastKurir(addressKurir parent, addressTransaksi P) {
  P->nextKurir = Nil;
  if (parent->firstTransaksi == Nil) {
    parent->firstTransaksi = P;
  } else {
    addressTransaksi curr = parent->firstTransaksi;
    while (curr->nextKurir != Nil) {
      curr = curr->nextKurir;
    }
    curr->nextKurir = P;
  }
}

/*
   I.S. parent dan target transaksi terdefinisi
   F.S. Melepaskan node target dari jalur JenisPengiriman (nextJenis) tanpa menghapus node
*/
void deleteTransaksiJenis(addressJP parent, addressTransaksi target) {
  if (parent == Nil || target == Nil) {
    return;
  }
  addressTransaksi curr = parent->firstTransaksi;
  addressTransaksi prec = Nil;
  bool found = false;

  while (curr != Nil && !found) {
    if (curr == target) {
      found = true;
    } else {
      prec = curr;
      curr = curr->nextJenis;
    }
  }

  if (found) {
    if (prec == Nil) {
      parent->firstTransaksi = target->nextJenis;
    } else {
      prec->nextJenis = target->nextJenis;
    }
    target->nextJenis = Nil;
  }
}

/*
   I.S. parent dan target transaksi terdefinisi
   F.S. Melepaskan node target dari jalur Kurir (nextKurir) tanpa menghapus node
*/
void deleteTransaksiKurir(addressKurir parent, addressTransaksi target) {
  if (parent == Nil || target == Nil) {
    return;
  }
  addressTransaksi curr = parent->firstTransaksi;
  addressTransaksi prec = Nil;
  bool found = false;

  while (curr != Nil && !found) {
    if (curr == target) {
      found = true;
    } else {
      prec = curr;
      curr = curr->nextKurir;
    }
  }

  if (found) {
    if (prec == Nil) {
      parent->firstTransaksi = target->nextKurir;
    } else {
      prec->nextKurir = target->nextKurir;
    }
    target->nextKurir = Nil;
  }
}

/*
   I.S. pointer transaksi t, namaJenisPengiriman, dan namaKurir terdefinisi
   F.S. Mencetak detail satu node transaksi ke layar
*/
static void CetakDetailTransaksi(addressTransaksi t, string namaJenisPengiriman,
                                 string namaKurir) {
  cout << fixed << setprecision(6);
  cout << "ID Transaksi     : " << t->info.id << endl;
  cout << "Nama Pelanggan   : " << t->info.namaPelanggan << endl;
  cout << "Latitude         : " << t->info.latitude << endl;
  cout << "Longitude        : " << t->info.longitude << endl;
  cout << "Jenis Pengiriman : " << namaJenisPengiriman
       << " (ID: " << t->info.jenisPengirimanId << ")" << endl;
  cout << "Kurir            : " << namaKurir << " (ID: " << t->info.kurirId
       << ")" << endl;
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
   I.S. listJP dan id terdefinisi
   F.S. Mengembalikan addressTransaksi dengan info.id == id, atau Nil jika tidak ditemukan
*/
addressTransaksi findElmTransaksi(ListJenisPengiriman listJP, int id) {
  addressJP currJP = listJP.first;
  addressTransaksi found = Nil;

  while (currJP != Nil && found == Nil) {
    addressTransaksi currT = currJP->firstTransaksi;
    while (currT != Nil && found == Nil) {
      if (currT->info.id == id) {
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
   F.S. Mengembalikan addressTransaksi pertama dengan info.namaPelanggan == namaPelanggan, atau Nil
*/
addressTransaksi findElmTransaksiByNama(ListJenisPengiriman listJP,
                                        string namaPelanggan) {
  addressJP currJP = listJP.first;
  addressTransaksi found = Nil;

  while (currJP != Nil && found == Nil) {
    addressTransaksi currT = currJP->firstTransaksi;
    while (currT != Nil && found == Nil) {
      if (currT->info.namaPelanggan == namaPelanggan) {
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
   I.S. listJP, listKurir, data transaksi, dan nextId terdefinisi
   F.S. Satu node transaksi dibuat dan dihubungkan ke kedua jalur MLL (nextJenis & nextKurir)
*/
int TambahTransaksi(ListJenisPengiriman &listJP, ListKurir &listKurir,
                    string namaPelanggan, double latitude, double longitude,
                    int jenisPengirimanId, int kurirId, int &nextId) {
  if (!ValidasiKoordinat(latitude, longitude)) {
    return -1;
  }

  addressJP jp = findElm(listJP, jenisPengirimanId);
  if (jp == Nil) {
    return -1;
  }

  addressKurir kurir = findElm(listKurir, kurirId);
  if (kurir == Nil) {
    return -1;
  }

  int maxId = 0;
  addressJP currJP = listJP.first;
  while (currJP != Nil) {
    addressTransaksi currT = currJP->firstTransaksi;
    while (currT != Nil) {
      if (currT->info.id > maxId) {
        maxId = currT->info.id;
      }
      currT = currT->nextJenis;
    }
    currJP = currJP->next;
  }

  int id = (nextId > maxId) ? nextId : (maxId + 1);
  nextId = id + 1;

  infotypeTransaksi x = {id,       namaPelanggan,     latitude,
                         longitude, jenisPengirimanId, kurirId};
  addressTransaksi baru = alokasiTransaksi(x);

  insertLastJenis(jp, baru);
  insertLastKurir(kurir, baru);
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
  if (id <= 0 || findElmTransaksi(listJP, id) != Nil) {
    return false;
  }

  if (!ValidasiKoordinat(latitude, longitude)) {
    return false;
  }

  addressJP jp = findElm(listJP, jenisPengirimanId);
  if (jp == Nil) {
    return false;
  }

  addressKurir kurir = findElm(listKurir, kurirId);
  if (kurir == Nil) {
    return false;
  }

  infotypeTransaksi x = {id,       namaPelanggan,     latitude,
                         longitude, jenisPengirimanId, kurirId};
  addressTransaksi baru = alokasiTransaksi(x);

  insertLastJenis(jp, baru);
  insertLastKurir(kurir, baru);
  return true;
}

/*
   I.S. listJP, listKurir, dan namaPelanggan terdefinisi
   F.S. Menampilkan seluruh transaksi yang memiliki namaPelanggan tersebut
*/
void TampilCariTransaksiByNama(ListJenisPengiriman listJP, ListKurir listKurir,
                               string namaPelanggan) {
  addressJP currJP = listJP.first;
  bool ada = false;

  while (currJP != Nil) {
    addressTransaksi currT = currJP->firstTransaksi;
    while (currT != Nil) {
      if (currT->info.namaPelanggan == namaPelanggan) {
        if (!ada) {
          cout << endl << "====================================" << endl;
          cout << "HASIL PENCARIAN TRANSAKSI" << endl;
          cout << "====================================" << endl;
          ada = true;
        }
        addressKurir kurir = findElm(listKurir, currT->info.kurirId);
        string namaKurir =
            (kurir != Nil) ? kurir->info.nama : "(Kurir Tidak Ditemukan)";
        CetakDetailTransaksi(currT, currJP->info.nama, namaKurir);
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
  addressJP currJP = listJP.first;
  bool ada = false;

  while (currJP != Nil) {
    addressTransaksi currT = currJP->firstTransaksi;
    while (currT != Nil) {
      if (!ada) {
        cout << endl << "====================================" << endl;
        cout << "DAFTAR SELURUH TRANSAKSI" << endl;
        cout << "====================================" << endl;
        ada = true;
      }
      addressKurir kurir = findElm(listKurir, currT->info.kurirId);
      string namaKurir =
          (kurir != Nil) ? kurir->info.nama : "(Kurir Tidak Ditemukan)";
      CetakDetailTransaksi(currT, currJP->info.nama, namaKurir);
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
  addressJP jp = findElm(listJP, jenisPengirimanId);
  if (jp == Nil) {
    cout << endl
         << "Jenis pengiriman dengan ID " << jenisPengirimanId
         << " tidak ditemukan!" << endl;
    return;
  }

  if (jp->firstTransaksi == Nil) {
    cout << endl
         << "Belum ada transaksi untuk jenis pengiriman \"" << jp->info.nama
         << "\"!" << endl;
    return;
  }

  cout << endl << "====================================" << endl;
  cout << "TRANSAKSI - " << jp->info.nama << endl;
  cout << "====================================" << endl;

  addressTransaksi currT = jp->firstTransaksi;
  while (currT != Nil) {
    addressKurir kurir = findElm(listKurir, currT->info.kurirId);
    string namaKurir =
        (kurir != Nil) ? kurir->info.nama : "(Kurir Tidak Ditemukan)";
    CetakDetailTransaksi(currT, jp->info.nama, namaKurir);
    currT = currT->nextJenis;
  }
}

/*
   I.S. listJP, listKurir, dan kurirId terdefinisi
   F.S. Menampilkan seluruh transaksi yang ditangani oleh Kurir melalui jalur nextKurir
*/
void TampilTransaksiByKurir(ListJenisPengiriman listJP, ListKurir listKurir,
                            int kurirId) {
  addressKurir kurir = findElm(listKurir, kurirId);
  if (kurir == Nil) {
    cout << endl
         << "Kurir dengan ID " << kurirId << " tidak ditemukan!" << endl;
    return;
  }

  if (kurir->firstTransaksi == Nil) {
    cout << endl
         << "Belum ada transaksi yang ditangani oleh kurir \""
         << kurir->info.nama << "\"!" << endl;
    return;
  }

  cout << endl << "====================================" << endl;
  cout << "TRANSAKSI KURIR - " << kurir->info.nama << endl;
  cout << "====================================" << endl;

  addressTransaksi currT = kurir->firstTransaksi;
  while (currT != Nil) {
    addressJP jp = findElm(listJP, currT->info.jenisPengirimanId);
    string namaJP =
        (jp != Nil) ? jp->info.nama : "(Jenis Tidak Ditemukan)";
    CetakDetailTransaksi(currT, namaJP, kurir->info.nama);
    currT = currT->nextKurir;
  }
}

/*
   I.S. listJP, listKurir, id, dan data baru terdefinisi
   F.S. Data transaksi diperbarui dan dipindahkan jalurnya jika parent berubah tanpa membuat node baru
*/
bool UbahTransaksi(ListJenisPengiriman &listJP, ListKurir &listKurir, int id,
                   string namaPelanggan, double latitude, double longitude,
                   int jenisPengirimanIdBaru, int kurirIdBaru) {
  if (!ValidasiKoordinat(latitude, longitude)) {
    return false;
  }

  addressJP newJP = findElm(listJP, jenisPengirimanIdBaru);
  if (newJP == Nil) {
    return false;
  }

  addressKurir newKurir = findElm(listKurir, kurirIdBaru);
  if (newKurir == Nil) {
    return false;
  }

  addressTransaksi target = findElmTransaksi(listJP, id);
  if (target == Nil) {
    return false;
  }

  addressJP oldJP = findElm(listJP, target->info.jenisPengirimanId);
  addressKurir oldKurir = findElm(listKurir, target->info.kurirId);

  target->info.namaPelanggan = namaPelanggan;
  target->info.latitude = latitude;
  target->info.longitude = longitude;

  if (oldJP == Nil || oldJP->info.id != newJP->info.id) {
    deleteTransaksiJenis(oldJP, target);
    target->info.jenisPengirimanId = newJP->info.id;
    insertLastJenis(newJP, target);
  }

  if (oldKurir == Nil || oldKurir->info.id != newKurir->info.id) {
    deleteTransaksiKurir(oldKurir, target);
    target->info.kurirId = newKurir->info.id;
    insertLastKurir(newKurir, target);
  }

  return true;
}

/*
   I.S. listJP, listKurir, dan id terdefinisi
   F.S. Jika ditemukan, node transaksi dilepas dari kedua jalur MLL lalu didealokasi tepat satu kali
*/
bool HapusTransaksi(ListJenisPengiriman &listJP, ListKurir &listKurir, int id) {
  addressTransaksi target = findElmTransaksi(listJP, id);
  if (target == Nil) {
    return false;
  }

  addressJP jp = findElm(listJP, target->info.jenisPengirimanId);
  addressKurir kurir = findElm(listKurir, target->info.kurirId);

  deleteTransaksiJenis(jp, target);
  deleteTransaksiKurir(kurir, target);

  dealokasiTransaksi(target);
  return true;
}

/*
   I.S. Pointer jp terdefinisi
   F.S. Seluruh node transaksi pada jalur nextJenis milik jp didealokasi, jp->firstTransaksi = Nil
*/
void ClearTransaksi(addressJP jp) {
  if (jp == Nil) {
    return;
  }

  addressTransaksi curr = jp->firstTransaksi;
  while (curr != Nil) {
    addressTransaksi next = curr->nextJenis;
    dealokasiTransaksi(curr);
    curr = next;
  }
  jp->firstTransaksi = Nil;
}

/*
   I.S. semuaTransaksi, ruteSementara, dikunjungi, index, total, koordinat gudang, dan jarakMinimum terdefinisi
   F.S. Mencari rute pengantaran paling efisien dengan Brute Force Open Route TSP secara rekursif
*/
static void CariRuteOptimal(addressTransaksi semuaTransaksi[],
                            addressTransaksi ruteSementara[], bool dikunjungi[],
                            int index, int total, double latGudang,
                            double lonGudang, addressTransaksi ruteTerbaik[],
                            double &jarakMinimum) {
  if (index == total) {
    double totalJarak = 0.0;
    double latSebelumnya = latGudang;
    double lonSebelumnya = lonGudang;

    int i = 0;
    while (i < total) {
      totalJarak += Haversine(latSebelumnya, lonSebelumnya,
                              ruteSementara[i]->info.latitude,
                              ruteSementara[i]->info.longitude);
      latSebelumnya = ruteSementara[i]->info.latitude;
      lonSebelumnya = ruteSementara[i]->info.longitude;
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
*/
void OptimasiRuteKurir(addressKurir kurir, double warehouseLat,
                       double warehouseLon) {
  if (kurir == Nil) {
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
  bool semuaValid = true;
  addressTransaksi curr = kurir->firstTransaksi;
  while (curr != Nil && semuaValid) {
    if (!ValidasiKoordinat(curr->info.latitude, curr->info.longitude)) {
      cout << endl
           << "Optimasi dibatalkan! Transaksi ID " << curr->info.id << " ("
           << curr->info.namaPelanggan << ") memiliki koordinat tidak valid ("
           << curr->info.latitude << ", " << curr->info.longitude << ")."
           << endl;
      semuaValid = false;
    } else {
      total++;
      curr = curr->nextKurir;
    }
  }

  if (!semuaValid) {
    return;
  }

  if (total == 0) {
    cout << endl
         << "Kurir \"" << kurir->info.nama << "\" belum memiliki transaksi."
         << endl;
    return;
  }

  const int MAX_BRUTE_FORCE = 10;
  if (total > MAX_BRUTE_FORCE) {
    cout << endl
         << "Peringatan: Kurir \"" << kurir->info.nama << "\" memiliki "
         << total << " transaksi." << endl;
    cout << "Algoritma Brute Force memiliki kompleksitas O(n!) sehingga "
            "dibatasi maksimal "
         << MAX_BRUTE_FORCE << " tujuan agar program tidak hang." << endl;
    cout << "Silakan kurangi atau bagi transaksi kurir terlebih dahulu."
         << endl;
    return;
  }

  addressTransaksi *semuaTransaksi = new addressTransaksi[total];
  addressTransaksi *ruteSementara = new addressTransaksi[total];
  addressTransaksi *ruteTerbaik = new addressTransaksi[total];
  bool *dikunjungi = new bool[total];

  curr = kurir->firstTransaksi;
  int idx = 0;
  while (curr != Nil) {
    semuaTransaksi[idx] = curr;
    ruteSementara[idx] = Nil;
    ruteTerbaik[idx] = Nil;
    dikunjungi[idx] = false;
    idx++;
    curr = curr->nextKurir;
  }

  double jarakMinimum = 1e18;
  if (total == 1) {
    ruteTerbaik[0] = semuaTransaksi[0];
    jarakMinimum = Haversine(warehouseLat, warehouseLon,
                             semuaTransaksi[0]->info.latitude,
                             semuaTransaksi[0]->info.longitude);
  } else {
    CariRuteOptimal(semuaTransaksi, ruteSementara, dikunjungi, 0, total,
                    warehouseLat, warehouseLon, ruteTerbaik, jarakMinimum);
  }

  cout << endl << "========================================" << endl;
  cout << "             HASIL OPTIMASI" << endl;
  cout << "========================================" << endl << endl;
  cout << fixed << setprecision(6);
  cout << "Kurir       : " << kurir->info.nama << endl;
  cout << "Titik Awal  : Gudang Utama (" << warehouseLat << ", "
       << warehouseLon << ")" << endl
       << endl;
  cout << "Urutan Pengiriman:" << endl << endl;

  int j = 0;
  while (j < total) {
    cout << fixed << setprecision(6);
    cout << j + 1 << ". " << ruteTerbaik[j]->info.namaPelanggan << " (TRX-"
         << ruteTerbaik[j]->info.id << ")" << endl;
    cout << "   Koordinat: " << ruteTerbaik[j]->info.latitude << ", "
         << ruteTerbaik[j]->info.longitude << endl;
    cout << "   Maps     : https://www.google.com/maps?q="
         << ruteTerbaik[j]->info.latitude << ","
         << ruteTerbaik[j]->info.longitude << endl
         << endl;
    j++;
  }

  cout << fixed << setprecision(2);
  cout << "----------------------------------------" << endl;
  cout << "Total Jarak : " << jarakMinimum << " KM" << endl;
  cout << "Titik Akhir : " << ruteTerbaik[total - 1]->info.namaPelanggan
       << endl;
  cout << "----------------------------------------" << endl;

  delete[] semuaTransaksi;
  delete[] ruteSementara;
  delete[] ruteTerbaik;
  delete[] dikunjungi;
}
