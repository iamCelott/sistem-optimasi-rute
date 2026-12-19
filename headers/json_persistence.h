#ifndef JSON_PERSISTENCE_H
#define JSON_PERSISTENCE_H

#include "jenis_pengiriman.h"
#include "kurir.h"
#include "transaksi.h"
#include <string>
using namespace std;

struct WarehouseConfig {
  double latitude;
  double longitude;
};

struct IdCounters {
  int nextJenisPengirimanId;
  int nextKurirId;
  int nextTransaksiId;
};

/* 
   I.S. sembarang
   F.S. WarehouseConfig diinisialisasi dengan koordinat default yang aman
*/
void InitWarehouseConfig(WarehouseConfig &warehouse);

/* 
   I.S. sembarang
   F.S. IdCounters diinisialisasi dengan nilai awal 1
*/
void InitIdCounters(IdCounters &counters);

/* 
   I.S. listJP, listKurir, warehouse, dan counters terinisialisasi
   F.S. Memuat jenis_pengiriman.json, kurir.json, transaksi.json, dan config.json dari dataDir,
        membangun kembali relasi SLL, DLL, dan kedua jalur MLL, serta menghitung ulang IdCounters
        berdasarkan ID terbesar + 1. Mengembalikan true jika jenis_pengiriman.json ditemukan.
*/
bool LoadAllData(ListJenisPengiriman &listJP, ListKurir &listKurir,
                 WarehouseConfig &warehouse, IdCounters &counters,
                 bool &configLoaded, const string &dataDir = "data");

/* 
   I.S. listJP, listKurir, dan warehouse terdefinisi
   F.S. Menyimpan jenis_pengiriman.json, kurir.json, transaksi.json, dan config.json (khusus warehouse)
        tanpa menyimpan pointer dan tanpa menyimpan counter ID di config.json.
*/
bool SaveAllData(ListJenisPengiriman listJP, ListKurir listKurir,
                 WarehouseConfig warehouse, const string &dataDir = "data");

/* 
   I.S. warehouse terdefinisi
   F.S. Menyimpan konfigurasi lokasi gudang ke dataDir/config.json
*/
bool SaveWarehouseConfig(WarehouseConfig warehouse,
                         const string &dataDir = "data");

/* 
   I.S. warehouse terdefinisi, latitude baru terdefinisi
   F.S. Jika latitude valid [-90, 90], memperbarui warehouse.latitude dan langsung menyimpan ke config.json
*/
bool UbahLatitudeGudang(WarehouseConfig &warehouse, double latitude,
                        const string &dataDir = "data");

/* 
   I.S. warehouse terdefinisi, longitude baru terdefinisi
   F.S. Jika longitude valid [-180, 180], memperbarui warehouse.longitude dan langsung menyimpan ke config.json
*/
bool UbahLongitudeGudang(WarehouseConfig &warehouse, double longitude,
                         const string &dataDir = "data");

/* 
   I.S. warehouse terdefinisi, latitude dan longitude baru terdefinisi
   F.S. Jika keduanya valid, memperbarui koordinat gudang dan langsung menyimpan ke config.json
*/
bool UbahKoordinatGudang(WarehouseConfig &warehouse, double latitude,
                         double longitude, const string &dataDir = "data");

#endif
