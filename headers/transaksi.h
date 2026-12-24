#ifndef TRANSAKSI_H
#define TRANSAKSI_H

#include "jenis_pengiriman.h"
#include "kurir.h"
#include <string>
using namespace std;

#define Nil nullptr

struct infotypeTransaksi {
  int id;
  string namaPelanggan;
  double latitude;
  double longitude;
  int jenisPengirimanId;
  int kurirId;
};

typedef struct Transaksi *addressTransaksi;

struct Transaksi {
  infotypeTransaksi info;
  addressTransaksi nextJenis;
  addressTransaksi nextKurir;
};

/*
   I.S. x terdefinisi
   F.S. Mengembalikan addressTransaksi hasil alokasi node baru dengan info = x, nextJenis = Nil, nextKurir = Nil
*/
addressTransaksi alokasiTransaksi(infotypeTransaksi x);

/*
   I.S. P terdefinisi
   F.S. Memori node transaksi yang ditunjuk P didealokasi dan P = Nil
*/
void dealokasiTransaksi(addressTransaksi &P);

/*
   I.S. parent dan P terdefinisi
   F.S. Node P disisipkan di akhir jalur parent->firstTransaksi (nextJenis)
*/
void insertLastJenis(addressJP parent, addressTransaksi P);

/*
   I.S. parent dan P terdefinisi
   F.S. Node P disisipkan di akhir jalur parent->firstTransaksi (nextKurir)
*/
void insertLastKurir(addressKurir parent, addressTransaksi P);

/*
   I.S. parent dan target terdefinisi
   F.S. Node target dilepaskan dari jalur nextJenis milik parent tanpa dealokasi
*/
void deleteTransaksiJenis(addressJP parent, addressTransaksi target);

/*
   I.S. parent dan target terdefinisi
   F.S. Node target dilepaskan dari jalur nextKurir milik parent tanpa dealokasi
*/
void deleteTransaksiKurir(addressKurir parent, addressTransaksi target);

/*
   I.S. listJP dan id terdefinisi
   F.S. Mengembalikan addressTransaksi dengan info.id == id, atau Nil jika tidak ditemukan
*/
addressTransaksi findElmTransaksi(ListJenisPengiriman listJP, int id);

/*
   I.S. listJP dan namaPelanggan terdefinisi
   F.S. Mengembalikan addressTransaksi pertama dengan info.namaPelanggan == namaPelanggan, atau Nil
*/
addressTransaksi findElmTransaksiByNama(ListJenisPengiriman listJP,
                                        string namaPelanggan);

/*
   I.S. Terdefinisi latitude dan longitude
   F.S. Mengembalikan true jika latitude dalam [-90, 90] dan longitude dalam [-180, 180]
*/
bool ValidasiKoordinat(double latitude, double longitude);

/*
   I.S. listJP, listKurir, data transaksi, dan nextId terdefinisi
   F.S. Satu node transaksi dibuat dan dihubungkan ke kedua jalur MLL (nextJenis & nextKurir)
        Mengembalikan ID transaksi baru, atau -1 jika gagal
*/
int TambahTransaksi(ListJenisPengiriman &listJP, ListKurir &listKurir,
                    string namaPelanggan, double latitude, double longitude,
                    int jenisPengirimanId, int kurirId, int &nextId);

/*
   I.S. listJP, listKurir, id, dan data transaksi terdefinisi (digunakan saat load dari JSON)
   F.S. Jika id unik, relasi valid, dan koordinat valid, node ditambahkan ke kedua jalur MLL
*/
bool TambahTransaksiDenganID(ListJenisPengiriman &listJP, ListKurir &listKurir,
                             int id, string namaPelanggan, double latitude,
                             double longitude, int jenisPengirimanId,
                             int kurirId);

/*
   I.S. listJP, listKurir, dan namaPelanggan terdefinisi
   F.S. Menampilkan seluruh transaksi yang cocok dengan namaPelanggan
*/
void TampilCariTransaksiByNama(ListJenisPengiriman listJP, ListKurir listKurir,
                               string namaPelanggan);

/*
   I.S. listJP dan listKurir terdefinisi
   F.S. Menampilkan seluruh transaksi dari semua jenis pengiriman
*/
void TampilTransaksi(ListJenisPengiriman listJP, ListKurir listKurir);

/*
   I.S. listJP, listKurir, dan jenisPengirimanId terdefinisi
   F.S. Menampilkan seluruh transaksi milik JenisPengiriman dengan jenisPengirimanId tersebut
*/
void TampilTransaksiByJenisPengiriman(ListJenisPengiriman listJP,
                                      ListKurir listKurir,
                                      int jenisPengirimanId);

/*
   I.S. listJP, listKurir, dan kurirId terdefinisi
   F.S. Menampilkan seluruh transaksi yang ditangani oleh Kurir dengan kurirId tersebut
*/
void TampilTransaksiByKurir(ListJenisPengiriman listJP, ListKurir listKurir,
                            int kurirId);

/*
   I.S. listJP, listKurir, id transaksi, dan data baru terdefinisi
   F.S. Data transaksi diperbarui dan dipindahkan jalurnya jika parent berubah tanpa membuat node baru
*/
bool UbahTransaksi(ListJenisPengiriman &listJP, ListKurir &listKurir, int id,
                   string namaPelanggan, double latitude, double longitude,
                   int jenisPengirimanIdBaru, int kurirIdBaru);

/*
   I.S. listJP, listKurir, dan id transaksi terdefinisi
   F.S. Node transaksi dilepas dari kedua jalur MLL lalu didealokasi tepat satu kali
*/
bool HapusTransaksi(ListJenisPengiriman &listJP, ListKurir &listKurir, int id);

/*
   I.S. Pointer jp terdefinisi
   F.S. Seluruh node transaksi pada jalur nextJenis milik jp didealokasi, jp->firstTransaksi = Nil
*/
void ClearTransaksi(addressJP jp);

/*
   I.S. Pointer kurir, warehouseLat, dan warehouseLon terdefinisi
   F.S. Menjalankan optimasi rute Brute Force (Open Route) untuk transaksi milik kurir
*/
void OptimasiRuteKurir(addressKurir kurir, double warehouseLat,
                       double warehouseLon);

#endif
