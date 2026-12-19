#ifndef TRANSAKSI_H
#define TRANSAKSI_H

#include "jenis_pengiriman.h"
#include "kurir.h"
#include <string>
using namespace std;

struct Transaksi {
  int id;
  string namaPelanggan;
  double latitude;
  double longitude;
  int jenisPengirimanId;
  int kurirId;
  Transaksi *nextJenis;
  Transaksi *nextKurir;
};

/* 
   I.S. Terdefinisi latitude dan longitude
   F.S. Mengembalikan true jika latitude dalam [-90, 90] dan longitude dalam [-180, 180], false jika tidak
*/
bool ValidasiKoordinat(double latitude, double longitude);

/* 
   I.S. listJP, listKurir, data transaksi, dan nextId terdefinisi
   F.S. Jika validasi terpenuhi (jenisPengirimanId dan kurirId tersedia, koordinat valid),
        satu node transaksi dibuat dan dihubungkan ke kedua jalur MLL:
        JenisPengiriman.firstTransaksi (via nextJenis) dan Kurir.firstTransaksi (via nextKurir).
        Mengembalikan ID transaksi baru, atau -1 jika gagal.
*/
int TambahTransaksi(ListJenisPengiriman &listJP, ListKurir &listKurir,
                    string namaPelanggan, double latitude, double longitude,
                    int jenisPengirimanId, int kurirId, int &nextId);

/* 
   I.S. listJP, listKurir, id, dan data transaksi terdefinisi (digunakan saat load dari JSON)
   F.S. Jika id unik secara global, relasi jenisPengirimanId & kurirId valid, dan koordinat valid,
        satu node transaksi ditambahkan ke kedua jalur MLL dan mengembalikan true; selain itu false.
*/
bool TambahTransaksiDenganID(ListJenisPengiriman &listJP, ListKurir &listKurir,
                             int id, string namaPelanggan, double latitude,
                             double longitude, int jenisPengirimanId,
                             int kurirId);

/* 
   I.S. listJP dan id terdefinisi
   F.S. Mengembalikan pointer ke transaksi dengan id yang dicari di seluruh parent JenisPengiriman, atau nullptr jika tidak ditemukan
*/
Transaksi *CariTransaksiByID(ListJenisPengiriman listJP, int id);

/* 
   I.S. listJP dan namaPelanggan terdefinisi
   F.S. Mengembalikan pointer ke transaksi pertama dengan namaPelanggan yang dicari, atau nullptr jika tidak ditemukan
*/
Transaksi *CariTransaksiByNama(ListJenisPengiriman listJP,
                               string namaPelanggan);

/* 
   I.S. listJP, listKurir, dan namaPelanggan terdefinisi
   F.S. Menampilkan seluruh transaksi yang cocok dengan namaPelanggan
*/
void TampilCariTransaksiByNama(ListJenisPengiriman listJP, ListKurir listKurir,
                               string namaPelanggan);

/* 
   I.S. listJP dan listKurir terdefinisi
   F.S. Menampilkan seluruh transaksi dari semua jenis pengiriman beserta nama jenis pengiriman dan nama kurir
*/
void TampilTransaksi(ListJenisPengiriman listJP, ListKurir listKurir);

/* 
   I.S. listJP, listKurir, dan jenisPengirimanId terdefinisi
   F.S. Menampilkan seluruh transaksi milik JenisPengiriman dengan jenisPengirimanId tersebut (via jalur nextJenis)
*/
void TampilTransaksiByJenisPengiriman(ListJenisPengiriman listJP,
                                      ListKurir listKurir,
                                      int jenisPengirimanId);

/* 
   I.S. listJP, listKurir, dan kurirId terdefinisi
   F.S. Menampilkan seluruh transaksi yang ditangani oleh Kurir dengan kurirId tersebut (via jalur nextKurir)
*/
void TampilTransaksiByKurir(ListJenisPengiriman listJP, ListKurir listKurir,
                            int kurirId);

/* 
   I.S. listJP, listKurir, id transaksi, dan data baru terdefinisi
   F.S. Jika transaksi ditemukan, koordinat valid, jenisPengirimanIdBaru valid, dan kurirIdBaru valid:
        data diperbarui. Jika jenisPengirimanId berubah, node dipindahkan hanya pada jalur nextJenis.
        Jika kurirId berubah, node dipindahkan hanya pada jalur nextKurir.
        Tidak membuat node baru. Mengembalikan true jika berhasil, false jika gagal.
*/
bool UbahTransaksi(ListJenisPengiriman &listJP, ListKurir &listKurir, int id,
                   string namaPelanggan, double latitude, double longitude,
                   int jenisPengirimanIdBaru, int kurirIdBaru);

/* 
   I.S. listJP, listKurir, dan id transaksi terdefinisi
   F.S. Jika ditemukan, node transaksi dilepas dari kedua jalur MLL (nextJenis dan nextKurir)
        lalu didealokasi tepat satu kali. Mengembalikan true jika berhasil, false jika tidak.
*/
bool HapusTransaksi(ListJenisPengiriman &listJP, ListKurir &listKurir, int id);

/* 
   I.S. Pointer jp terdefinisi
   F.S. Seluruh node transaksi pada jalur nextJenis milik jp didealokasi, jp->firstTransaksi = nullptr
*/
void ClearTransaksi(JenisPengiriman *jp);

/* 
   I.S. Pointer kurir, warehouseLat, dan warehouseLon terdefinisi
   F.S. Menjalankan optimasi rute Brute Force (Open Route) untuk seluruh transaksi pada kurir->firstTransaksi
        menggunakan Haversine, lalu menampilkan urutan kunjungan dan total jarak terpendek.
*/
void OptimasiRuteKurir(Kurir *kurir, double warehouseLat, double warehouseLon);

#endif
