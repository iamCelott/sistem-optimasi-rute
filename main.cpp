#include "headers/bst_jarak.h"
#include "headers/jenis_pengiriman.h"
#include "headers/json_persistence.h"
#include "headers/kurir.h"
#include "headers/transaksi.h"

#include <iomanip>
#include <iostream>
#include <string>

using namespace std;

/* 
   I.S. stream cin mungkin dalam status error atau masih memiliki sisa buffer
   F.S. Status error cin dibersihkan dan sisa karakter pada buffer baris dibuang
*/
static void BersihkanInput() {
  cin.clear();
  cin.ignore(10000, '\n');
}

/* 
   I.S. prompt dan variabel hasil terdefinisi
   F.S. Menampilkan prompt, membaca nilai integer ke hasil. Mengembalikan true jika valid, false jika gagal
*/
static bool BacaInt(const string &prompt, int &hasil) {
  cout << prompt;
  if (!(cin >> hasil)) {
    BersihkanInput();
    cout << endl << "Input harus berupa angka!" << endl;
    return false;
  }
  BersihkanInput();
  return true;
}

/* 
   I.S. prompt dan variabel hasil terdefinisi
   F.S. Menampilkan prompt, membaca nilai double ke hasil. Mengembalikan true jika valid, false jika gagal
*/
static bool BacaDouble(const string &prompt, double &hasil) {
  cout << prompt;
  if (!(cin >> hasil)) {
    BersihkanInput();
    cout << endl << "Input harus berupa angka desimal!" << endl;
    return false;
  }
  BersihkanInput();
  return true;
}

/* 
   I.S. prompt terdefinisi
   F.S. Menampilkan prompt dan mengembalikan satu baris string yang dibaca dari input
*/
static string BacaString(const string &prompt) {
  string nilai;
  cout << prompt;
  getline(cin, nilai);
  return nilai;
}

/* 
   I.S. listJP, listKurir, warehouse, dan counters terdefinisi
   F.S. Menjalankan submenu manajemen jenis pengiriman (CRUD & pencarian) hingga pengguna memilih kembali
*/
static void MenuJenisPengiriman(ListJenisPengiriman &listJP,
                                ListKurir &listKurir,
                                WarehouseConfig warehouse,
                                IdCounters &counters) {
  bool running = true;

  while (running) {
    cout << endl << "====================================" << endl;
    cout << "MANAJEMEN JENIS PENGIRIMAN" << endl;
    cout << "====================================" << endl;
    cout << "1. Tambah Data" << endl;
    cout << "2. Tampilkan Data" << endl;
    cout << "3. Ubah Data" << endl;
    cout << "4. Hapus Data" << endl;
    cout << "5. Cari Data" << endl;
    cout << "0. Kembali" << endl;

    int opsi = 0;
    if (BacaInt("Pilih Menu: ", opsi)) {
      switch (opsi) {
      case 1: {
        string nama = BacaString("\nMasukkan nama jenis pengiriman: ");
        if (nama.empty()) {
          cout << endl << "Nama jenis pengiriman tidak boleh kosong!" << endl;
        } else {
          int idBaru = TambahJenisPengiriman(listJP, nama,
                                             counters.nextJenisPengirimanId);
          SaveAllData(listJP, listKurir, warehouse, "data");
          cout << endl
               << "Jenis pengiriman berhasil ditambahkan dengan ID " << idBaru
               << "!" << endl;
        }
        break;
      }

      case 2: {
        if (listJP.head == nullptr) {
          cout << endl << "Belum ada jenis pengiriman yang terdaftar!" << endl;
        } else {
          cout << endl << "====================================" << endl;
          cout << "DAFTAR SELURUH JENIS PENGIRIMAN" << endl;
          cout << "====================================" << endl;
          TampilJenisPengiriman(listJP);
        }
        break;
      }

      case 3: {
        if (listJP.head == nullptr) {
          cout << endl << "Belum ada jenis pengiriman yang terdaftar!" << endl;
        } else {
          int id = 0;
          if (!BacaInt("\nMasukkan ID jenis pengiriman yang ingin diubah: ",
                       id)) {
            break;
          }
          JenisPengiriman *jp = CariJenisPengirimanByID(listJP, id);
          if (jp == nullptr) {
            cout << endl
                 << "Jenis pengiriman dengan ID " << id << " tidak ditemukan!"
                 << endl;
          } else {
            string namaBaru =
                BacaString("Masukkan nama baru jenis pengiriman: ");
            if (namaBaru.empty()) {
              cout << endl << "Nama tidak boleh kosong!" << endl;
            } else {
              UbahJenisPengiriman(listJP, id, namaBaru);
              SaveAllData(listJP, listKurir, warehouse, "data");
              cout << endl
                   << "Data jenis pengiriman berhasil diperbarui!" << endl;
            }
          }
        }
        break;
      }

      case 4: {
        if (listJP.head == nullptr) {
          cout << endl << "Belum ada jenis pengiriman yang terdaftar!" << endl;
        } else {
          int id = 0;
          if (!BacaInt("\nMasukkan ID jenis pengiriman yang ingin dihapus: ",
                       id)) {
            break;
          }
          JenisPengiriman *jp = CariJenisPengirimanByID(listJP, id);
          if (jp == nullptr) {
            cout << endl
                 << "Jenis pengiriman dengan ID " << id << " tidak ditemukan!"
                 << endl;
          } else if (jp->firstTransaksi != nullptr) {
            cout << endl
                 << "Penghapusan ditolak! Jenis pengiriman \"" << jp->nama
                 << "\" masih memiliki " << HitungTransaksi(jp)
                 << " transaksi." << endl;
            cout << "Pindahkan atau hapus seluruh transaksi terkait terlebih "
                    "dahulu."
                 << endl;
          } else if (HapusJenisPengiriman(listJP, id)) {
            SaveAllData(listJP, listKurir, warehouse, "data");
            cout << endl << "Jenis pengiriman berhasil dihapus!" << endl;
          }
        }
        break;
      }

      case 5: {
        if (listJP.head == nullptr) {
          cout << endl << "Belum ada jenis pengiriman yang terdaftar!" << endl;
        } else {
          cout << endl << "Cari berdasarkan:" << endl;
          cout << "1. ID" << endl;
          cout << "2. Nama" << endl;
          int metode = 0;
          if (!BacaInt("Pilih metode pencarian: ", metode)) {
            break;
          }

          JenisPengiriman *hasil = nullptr;
          if (metode == 1) {
            int id = 0;
            if (!BacaInt("Masukkan ID jenis pengiriman: ", id)) {
              break;
            }
            hasil = CariJenisPengirimanByID(listJP, id);
          } else if (metode == 2) {
            string nama = BacaString("Masukkan nama jenis pengiriman: ");
            hasil = CariJenisPengirimanByNama(listJP, nama);
          } else {
            cout << endl << "Metode pencarian tidak valid!" << endl;
            break;
          }

          if (hasil == nullptr) {
            cout << endl << "Jenis pengiriman tidak ditemukan!" << endl;
          } else {
            cout << endl << "====================================" << endl;
            cout << "DATA JENIS PENGIRIMAN DITEMUKAN" << endl;
            cout << "====================================" << endl;
            cout << "ID               : " << hasil->id << endl;
            cout << "Nama             : " << hasil->nama << endl;
            cout << "Jumlah Transaksi : " << HitungTransaksi(hasil) << endl;
            cout << "====================================" << endl;
          }
        }
        break;
      }

      case 0:
        running = false;
        break;

      default:
        cout << endl << "Opsi yang anda masukkan tidak valid!" << endl;
        break;
      }
    }
  }
}

/* 
   I.S. listJP, listKurir, warehouse, dan counters terdefinisi
   F.S. Menjalankan submenu manajemen kurir (CRUD & pencarian) hingga pengguna memilih kembali
*/
static void MenuKurir(ListJenisPengiriman &listJP, ListKurir &listKurir,
                      WarehouseConfig warehouse, IdCounters &counters) {
  bool running = true;

  while (running) {
    cout << endl << "====================================" << endl;
    cout << "MANAJEMEN KURIR" << endl;
    cout << "====================================" << endl;
    cout << "1. Tambah Data" << endl;
    cout << "2. Tampilkan Data" << endl;
    cout << "3. Ubah Data" << endl;
    cout << "4. Hapus Data" << endl;
    cout << "5. Cari Data" << endl;
    cout << "0. Kembali" << endl;

    int opsi = 0;
    if (BacaInt("Pilih Menu: ", opsi)) {
      switch (opsi) {
      case 1: {
        string nama = BacaString("\nMasukkan nama kurir: ");
        if (nama.empty()) {
          cout << endl << "Nama kurir tidak boleh kosong!" << endl;
          break;
        }
        string telp = BacaString("Masukkan nomor telepon kurir: ");
        if (telp.empty()) {
          cout << endl << "Nomor telepon kurir tidak boleh kosong!" << endl;
          break;
        }

        int idBaru = TambahKurir(listKurir, nama, telp, counters.nextKurirId);
        SaveAllData(listJP, listKurir, warehouse, "data");
        cout << endl
             << "Kurir berhasil ditambahkan dengan ID " << idBaru << "!" << endl;
        break;
      }

      case 2: {
        if (listKurir.head == nullptr) {
          cout << endl << "Belum ada kurir yang terdaftar!" << endl;
        } else {
          cout << endl << "Urutan tampil:" << endl;
          cout << "1. Head ke Tail (Maju)" << endl;
          cout << "2. Tail ke Head (Mundur)" << endl;
          int arah = 0;
          if (!BacaInt("Pilih urutan: ", arah)) {
            break;
          }
          if (arah == 1) {
            cout << endl << "====================================" << endl;
            cout << "DAFTAR KURIR (HEAD -> TAIL)" << endl;
            cout << "====================================" << endl;
            TampilKurir(listKurir);
          } else if (arah == 2) {
            cout << endl << "====================================" << endl;
            cout << "DAFTAR KURIR (TAIL -> HEAD)" << endl;
            cout << "====================================" << endl;
            TampilKurirReverse(listKurir);
          } else {
            cout << endl << "Pilihan urutan tidak valid!" << endl;
          }
        }
        break;
      }

      case 3: {
        if (listKurir.head == nullptr) {
          cout << endl << "Belum ada kurir yang terdaftar!" << endl;
        } else {
          int id = 0;
          if (!BacaInt("\nMasukkan ID kurir yang ingin diubah: ", id)) {
            break;
          }
          Kurir *kurir = CariKurirByID(listKurir, id);
          if (kurir == nullptr) {
            cout << endl
                 << "Kurir dengan ID " << id << " tidak ditemukan!" << endl;
          } else {
            string namaBaru = BacaString("Masukkan nama baru kurir: ");
            string telpBaru = BacaString("Masukkan nomor telepon baru kurir: ");
            if (namaBaru.empty() || telpBaru.empty()) {
              cout << endl
                   << "Nama dan nomor telepon kurir tidak boleh kosong!" << endl;
            } else {
              UbahKurir(listKurir, id, namaBaru, telpBaru);
              SaveAllData(listJP, listKurir, warehouse, "data");
              cout << endl << "Data kurir berhasil diperbarui!" << endl;
            }
          }
        }
        break;
      }

      case 4: {
        if (listKurir.head == nullptr) {
          cout << endl << "Belum ada kurir yang terdaftar!" << endl;
        } else {
          int id = 0;
          if (!BacaInt("\nMasukkan ID kurir yang ingin dihapus: ", id)) {
            break;
          }
          Kurir *kurir = CariKurirByID(listKurir, id);
          if (kurir == nullptr) {
            cout << endl
                 << "Kurir dengan ID " << id << " tidak ditemukan!" << endl;
          } else if (kurir->firstTransaksi != nullptr) {
            cout << endl
                 << "Penghapusan ditolak! Kurir \"" << kurir->nama
                 << "\" masih menangani " << HitungTransaksi(kurir)
                 << " transaksi." << endl;
            cout << "Pindahkan transaksi ke kurir lain atau hapus transaksi "
                    "terkait terlebih dahulu."
                 << endl;
          } else if (HapusKurir(listKurir, id)) {
            SaveAllData(listJP, listKurir, warehouse, "data");
            cout << endl << "Kurir berhasil dihapus!" << endl;
          }
        }
        break;
      }

      case 5: {
        if (listKurir.head == nullptr) {
          cout << endl << "Belum ada kurir yang terdaftar!" << endl;
        } else {
          cout << endl << "Cari berdasarkan:" << endl;
          cout << "1. ID" << endl;
          cout << "2. Nama" << endl;
          int metode = 0;
          if (!BacaInt("Pilih metode pencarian: ", metode)) {
            break;
          }

          Kurir *hasil = nullptr;
          if (metode == 1) {
            int id = 0;
            if (!BacaInt("Masukkan ID kurir: ", id)) {
              break;
            }
            hasil = CariKurirByID(listKurir, id);
          } else if (metode == 2) {
            string nama = BacaString("Masukkan nama kurir: ");
            hasil = CariKurirByNama(listKurir, nama);
          } else {
            cout << endl << "Metode pencarian tidak valid!" << endl;
            break;
          }

          if (hasil == nullptr) {
            cout << endl << "Kurir tidak ditemukan!" << endl;
          } else {
            cout << endl << "====================================" << endl;
            cout << "DATA KURIR DITEMUKAN" << endl;
            cout << "====================================" << endl;
            cout << "ID               : " << hasil->id << endl;
            cout << "Nama             : " << hasil->nama << endl;
            cout << "Nomor Telepon    : " << hasil->nomorTelepon << endl;
            cout << "Jumlah Transaksi : " << HitungTransaksi(hasil) << endl;
            cout << "====================================" << endl;
          }
        }
        break;
      }

      case 0:
        running = false;
        break;

      default:
        cout << endl << "Opsi yang anda masukkan tidak valid!" << endl;
        break;
      }
    }
  }
}

/* 
   I.S. listJP, listKurir, warehouse, dan counters terdefinisi
   F.S. Menjalankan submenu manajemen transaksi (CRUD MLL dan pencarian)
*/
static void MenuTransaksi(ListJenisPengiriman &listJP, ListKurir &listKurir,
                          WarehouseConfig warehouse, IdCounters &counters) {
  bool running = true;

  while (running) {
    cout << endl << "====================================" << endl;
    cout << "MANAJEMEN TRANSAKSI" << endl;
    cout << "====================================" << endl;
    cout << "1. Tambah Data" << endl;
    cout << "2. Tampilkan Seluruh Transaksi" << endl;
    cout << "3. Tampilkan Transaksi berdasarkan Jenis Pengiriman" << endl;
    cout << "4. Tampilkan Transaksi berdasarkan Kurir" << endl;
    cout << "5. Ubah Data" << endl;
    cout << "6. Hapus Data" << endl;
    cout << "7. Cari Data" << endl;
    cout << "0. Kembali" << endl;

    int opsi = 0;
    if (BacaInt("Pilih Menu: ", opsi)) {
      switch (opsi) {
      case 1: {
        if (listJP.head == nullptr) {
          cout << endl
               << "Jenis pengiriman belum tersedia! Tambahkan jenis pengiriman "
                  "terlebih dahulu."
               << endl;
          break;
        }
        if (listKurir.head == nullptr) {
          cout << endl
               << "Kurir belum tersedia! Tambahkan kurir terlebih dahulu."
               << endl;
          break;
        }

        string namaPelanggan = BacaString("\nMasukkan nama pelanggan: ");
        if (namaPelanggan.empty()) {
          cout << endl << "Nama pelanggan tidak boleh kosong!" << endl;
          break;
        }

        double lat = 0.0;
        double lon = 0.0;
        if (!BacaDouble("Masukkan latitude (-90 s.d. 90): ", lat)) {
          break;
        }
        if (!BacaDouble("Masukkan longitude (-180 s.d. 180): ", lon)) {
          break;
        }
        if (!ValidasiKoordinat(lat, lon)) {
          cout << endl
               << "Koordinat tidak valid! Latitude harus -90..90 dan Longitude "
                  "harus -180..180."
               << endl;
          break;
        }

        cout << endl << "--- Daftar Jenis Pengiriman ---" << endl;
        TampilJenisPengiriman(listJP);
        int jpId = 0;
        if (!BacaInt("Pilih ID jenis pengiriman: ", jpId)) {
          break;
        }
        if (CariJenisPengirimanByID(listJP, jpId) == nullptr) {
          cout << endl
               << "Jenis pengiriman dengan ID " << jpId << " tidak ditemukan!"
               << endl;
          break;
        }

        cout << endl << "--- Daftar Kurir ---" << endl;
        TampilKurir(listKurir);
        int kurirId = 0;
        if (!BacaInt("Pilih ID kurir: ", kurirId)) {
          break;
        }
        if (CariKurirByID(listKurir, kurirId) == nullptr) {
          cout << endl
               << "Kurir dengan ID " << kurirId << " tidak ditemukan!" << endl;
          break;
        }

        int idBaru = TambahTransaksi(listJP, listKurir, namaPelanggan, lat, lon,
                                     jpId, kurirId, counters.nextTransaksiId);
        if (idBaru > 0) {
          SaveAllData(listJP, listKurir, warehouse, "data");
          cout << endl
               << "Transaksi berhasil ditambahkan dengan ID " << idBaru << "!"
               << endl;
        } else {
          cout << endl << "Gagal menambahkan transaksi!" << endl;
        }
        break;
      }

      case 2:
        TampilTransaksi(listJP, listKurir);
        break;

      case 3: {
        if (listJP.head == nullptr) {
          cout << endl << "Belum ada jenis pengiriman yang terdaftar!" << endl;
        } else {
          cout << endl << "--- Daftar Jenis Pengiriman ---" << endl;
          TampilJenisPengiriman(listJP);
          int jpId = 0;
          if (BacaInt("Pilih ID jenis pengiriman: ", jpId)) {
            TampilTransaksiByJenisPengiriman(listJP, listKurir, jpId);
          }
        }
        break;
      }

      case 4: {
        if (listKurir.head == nullptr) {
          cout << endl << "Belum ada kurir yang terdaftar!" << endl;
        } else {
          cout << endl << "--- Daftar Kurir ---" << endl;
          TampilKurir(listKurir);
          int kurirId = 0;
          if (BacaInt("Pilih ID kurir: ", kurirId)) {
            TampilTransaksiByKurir(listJP, listKurir, kurirId);
          }
        }
        break;
      }

      case 5: {
        int id = 0;
        if (!BacaInt("\nMasukkan ID transaksi yang ingin diubah: ", id)) {
          break;
        }
        Transaksi *t = CariTransaksiByID(listJP, id);
        if (t == nullptr) {
          cout << endl
               << "Transaksi dengan ID " << id << " tidak ditemukan!" << endl;
          break;
        }

        string namaBaru = BacaString("Masukkan nama pelanggan baru: ");
        if (namaBaru.empty()) {
          cout << endl << "Nama pelanggan tidak boleh kosong!" << endl;
          break;
        }

        double latBaru = 0.0;
        double lonBaru = 0.0;
        if (!BacaDouble("Masukkan latitude baru (-90 s.d. 90): ", latBaru)) {
          break;
        }
        if (!BacaDouble("Masukkan longitude baru (-180 s.d. 180): ", lonBaru)) {
          break;
        }
        if (!ValidasiKoordinat(latBaru, lonBaru)) {
          cout << endl
               << "Koordinat tidak valid! Latitude harus -90..90 dan Longitude "
                  "harus -180..180."
               << endl;
          break;
        }

        cout << endl << "--- Daftar Jenis Pengiriman ---" << endl;
        TampilJenisPengiriman(listJP);
        int jpIdBaru = 0;
        if (!BacaInt("Pilih ID jenis pengiriman baru: ", jpIdBaru)) {
          break;
        }
        if (CariJenisPengirimanByID(listJP, jpIdBaru) == nullptr) {
          cout << endl
               << "Jenis pengiriman dengan ID " << jpIdBaru
               << " tidak ditemukan!" << endl;
          break;
        }

        cout << endl << "--- Daftar Kurir ---" << endl;
        TampilKurir(listKurir);
        int kurirIdBaru = 0;
        if (!BacaInt("Pilih ID kurir baru: ", kurirIdBaru)) {
          break;
        }
        if (CariKurirByID(listKurir, kurirIdBaru) == nullptr) {
          cout << endl
               << "Kurir dengan ID " << kurirIdBaru << " tidak ditemukan!"
               << endl;
          break;
        }

        if (UbahTransaksi(listJP, listKurir, id, namaBaru, latBaru, lonBaru,
                          jpIdBaru, kurirIdBaru)) {
          SaveAllData(listJP, listKurir, warehouse, "data");
          cout << endl << "Data transaksi berhasil diperbarui!" << endl;
        } else {
          cout << endl << "Gagal memperbarui data transaksi!" << endl;
        }
        break;
      }

      case 6: {
        int id = 0;
        if (!BacaInt("\nMasukkan ID transaksi yang ingin dihapus: ", id)) {
          break;
        }
        if (HapusTransaksi(listJP, listKurir, id)) {
          SaveAllData(listJP, listKurir, warehouse, "data");
          cout << endl << "Transaksi berhasil dihapus!" << endl;
        } else {
          cout << endl
               << "Transaksi dengan ID " << id << " tidak ditemukan!" << endl;
        }
        break;
      }

      case 7: {
        cout << endl << "Cari berdasarkan:" << endl;
        cout << "1. ID Transaksi" << endl;
        cout << "2. Nama Pelanggan" << endl;
        int metode = 0;
        if (!BacaInt("Pilih metode pencarian: ", metode)) {
          break;
        }

        if (metode == 1) {
          int id = 0;
          if (!BacaInt("Masukkan ID transaksi: ", id)) {
            break;
          }
          Transaksi *hasil = CariTransaksiByID(listJP, id);
          if (hasil == nullptr) {
            cout << endl
                 << "Transaksi dengan ID " << id << " tidak ditemukan!" << endl;
          } else {
            JenisPengiriman *jp =
                CariJenisPengirimanByID(listJP, hasil->jenisPengirimanId);
            Kurir *kurir = CariKurirByID(listKurir, hasil->kurirId);
            string namaJP = (jp != nullptr) ? jp->nama : "-";
            string namaKurir = (kurir != nullptr) ? kurir->nama : "-";

            cout << fixed << setprecision(6);
            cout << endl << "====================================" << endl;
            cout << "DATA TRANSAKSI DITEMUKAN" << endl;
            cout << "====================================" << endl;
            cout << "ID Transaksi     : " << hasil->id << endl;
            cout << "Nama Pelanggan   : " << hasil->namaPelanggan << endl;
            cout << "Latitude         : " << hasil->latitude << endl;
            cout << "Longitude        : " << hasil->longitude << endl;
            cout << "Jenis Pengiriman : " << namaJP << endl;
            cout << "Kurir            : " << namaKurir << endl;
            cout << "====================================" << endl;
          }
        } else if (metode == 2) {
          string nama = BacaString("Masukkan nama pelanggan: ");
          TampilCariTransaksiByNama(listJP, listKurir, nama);
        } else {
          cout << endl << "Metode pencarian tidak valid!" << endl;
        }
        break;
      }

      case 0:
        running = false;
        break;

      default:
        cout << endl << "Opsi yang anda masukkan tidak valid!" << endl;
        break;
      }
    }
  }
}

/* 
   I.S. warehouse terdefinisi
   F.S. Menjalankan submenu pengaturan koordinat lokasi gudang utama
*/
static void MenuPengaturanGudang(WarehouseConfig &warehouse) {
  bool running = true;

  while (running) {
    cout << endl << "========================================" << endl;
    cout << "       PENGATURAN LOKASI GUDANG" << endl;
    cout << "========================================" << endl << endl;
    cout << fixed << setprecision(6);
    cout << "Lokasi Gudang Saat Ini:" << endl;
    cout << "Latitude  : " << warehouse.latitude << endl;
    cout << "Longitude : " << warehouse.longitude << endl << endl;
    cout << "1. Ubah Latitude" << endl;
    cout << "2. Ubah Longitude" << endl;
    cout << "3. Ubah Latitude dan Longitude" << endl;
    cout << "0. Kembali" << endl << endl;

    int opsi = 0;
    if (BacaInt("Pilih Menu: ", opsi)) {
      switch (opsi) {
      case 1: {
        double lat = 0.0;
        if (!BacaDouble("\nMasukkan latitude baru (-90 s.d. 90): ", lat)) {
          break;
        }
        if (UbahLatitudeGudang(warehouse, lat, "data")) {
          cout << endl
               << "Latitude gudang berhasil diperbarui dan disimpan!" << endl;
        } else {
          cout << endl
               << "Gagal! Latitude harus berada di antara -90 sampai 90."
               << endl;
        }
        break;
      }

      case 2: {
        double lon = 0.0;
        if (!BacaDouble("\nMasukkan longitude baru (-180 s.d. 180): ", lon)) {
          break;
        }
        if (UbahLongitudeGudang(warehouse, lon, "data")) {
          cout << endl
               << "Longitude gudang berhasil diperbarui dan disimpan!" << endl;
        } else {
          cout << endl
               << "Gagal! Longitude harus berada di antara -180 sampai 180."
               << endl;
        }
        break;
      }

      case 3: {
        double lat = 0.0;
        double lon = 0.0;
        if (!BacaDouble("\nMasukkan latitude baru (-90 s.d. 90): ", lat)) {
          break;
        }
        if (!BacaDouble("Masukkan longitude baru (-180 s.d. 180): ", lon)) {
          break;
        }
        if (UbahKoordinatGudang(warehouse, lat, lon, "data")) {
          cout << endl
               << "Koordinat gudang berhasil diperbarui dan disimpan!" << endl;
        } else {
          cout << endl
               << "Gagal! Latitude harus -90..90 dan Longitude harus -180..180."
               << endl;
        }
        break;
      }

      case 0:
        running = false;
        break;

      default:
        cout << endl << "Opsi yang anda masukkan tidak valid!" << endl;
        break;
      }
    }
  }
}

/* 
   I.S. listKurir dan warehouse terdefinisi
   F.S. Menampilkan daftar kurir, meminta pilihan ID kurir, dan menjalankan optimasi rute kurir
*/
static void MenuOptimasiRute(ListKurir listKurir, WarehouseConfig warehouse) {
  cout << endl << "========================================" << endl;
  cout << "         SIMOTE - OPTIMASI RUTE" << endl;
  cout << "========================================" << endl << endl;

  if (listKurir.head == nullptr) {
    cout << "Belum ada kurir yang terdaftar! Tambahkan kurir terlebih dahulu."
         << endl;
    return;
  }

  cout << "Daftar Kurir:" << endl;
  Kurir *curr = listKurir.head;
  while (curr != nullptr) {
    cout << curr->id << ". " << curr->nama
         << " (Transaksi: " << HitungTransaksi(curr) << ")" << endl;
    curr = curr->next;
  }
  cout << endl;

  int kurirId = 0;
  if (!BacaInt("Pilih Kurir (ID): ", kurirId)) {
    return;
  }

  Kurir *kurir = CariKurirByID(listKurir, kurirId);
  if (kurir == nullptr) {
    cout << endl << "Kurir dengan ID " << kurirId << " tidak ditemukan!"
         << endl;
    return;
  }

  OptimasiRuteKurir(kurir, warehouse.latitude, warehouse.longitude);
}

/* 
   I.S. listJP, listKurir, dan warehouse terdefinisi
   F.S. Membangun BST indeks jarak transaksi dari gudang dan menjalankan submenu analisis BST
*/
static void MenuAnalisisBST(ListJenisPengiriman listJP, ListKurir listKurir,
                            WarehouseConfig warehouse) {
  BSTJarakNode *root;
  InitBST(root);
  BangunBSTDariMLL(root, listJP, warehouse.latitude, warehouse.longitude);

  bool running = true;
  while (running) {
    cout << endl << "========================================" << endl;
    cout << "   ANALISIS JARAK PENGIRIMAN (BST)" << endl;
    cout << "========================================" << endl << endl;
    cout << fixed << setprecision(6);
    cout << "Titik Gudang: " << warehouse.latitude << ", "
         << warehouse.longitude << endl
         << endl;
    cout << "1. Tampilkan Pengiriman Terdekat -> Terjauh (In-Order)" << endl;
    cout << "2. Tampilkan Pengiriman Terjauh -> Terdekat" << endl;
    cout << "3. Filter Pengiriman Berdasarkan Radius (KM)" << endl;
    cout << "4. Lihat Pengiriman Terdekat & Terjauh (Min / Max)" << endl;
    cout << "0. Kembali" << endl << endl;

    int opsi = 0;
    if (BacaInt("Pilih Menu: ", opsi)) {
      switch (opsi) {
      case 1: {
        if (root == nullptr) {
          cout << endl << "Belum ada transaksi yang terdaftar!" << endl;
        } else {
          cout << endl << "====================================" << endl;
          cout << "PENGIRIMAN TERDEKAT -> TERJAUH" << endl;
          cout << "====================================" << endl;
          TampilInOrderBST(root, listJP, listKurir);
        }
        break;
      }

      case 2: {
        if (root == nullptr) {
          cout << endl << "Belum ada transaksi yang terdaftar!" << endl;
        } else {
          cout << endl << "====================================" << endl;
          cout << "PENGIRIMAN TERJAUH -> TERDEKAT" << endl;
          cout << "====================================" << endl;
          TampilReverseInOrderBST(root, listJP, listKurir);
        }
        break;
      }

      case 3: {
        if (root == nullptr) {
          cout << endl << "Belum ada transaksi yang terdaftar!" << endl;
        } else {
          double radius = 0.0;
          if (!BacaDouble("\nMasukkan radius maksimal (KM): ", radius)) {
            break;
          }
          if (radius < 0.0) {
            cout << endl << "Radius tidak boleh negatif!" << endl;
            break;
          }
          cout << fixed << setprecision(2);
          cout << endl << "====================================" << endl;
          cout << "PENGIRIMAN DALAM RADIUS <= " << radius << " KM" << endl;
          cout << "====================================" << endl;
          int jumlah = TampilFilterRadiusBST(root, listJP, listKurir, radius);
          if (jumlah == 0) {
            cout << "Tidak ada pengiriman dalam radius tersebut." << endl;
          } else {
            cout << "Total ditemukan: " << jumlah << " transaksi." << endl;
          }
        }
        break;
      }

      case 4: {
        if (root == nullptr) {
          cout << endl << "Belum ada transaksi yang terdaftar!" << endl;
        } else {
          BSTJarakNode *minNode = FindMinBST(root);
          BSTJarakNode *maxNode = FindMaxBST(root);

          cout << endl << "====================================" << endl;
          cout << "PENGIRIMAN TERDEKAT & TERJAUH" << endl;
          cout << "====================================" << endl;
          cout << fixed << setprecision(2);
          if (minNode != nullptr) {
            cout << "[Terdekat] TRX-" << minNode->transaksi->id << " - "
                 << minNode->transaksi->namaPelanggan << " ("
                 << minNode->jarakDariGudang << " KM)" << endl;
          }
          if (maxNode != nullptr) {
            cout << "[Terjauh]  TRX-" << maxNode->transaksi->id << " - "
                 << maxNode->transaksi->namaPelanggan << " ("
                 << maxNode->jarakDariGudang << " KM)" << endl;
          }
          cout << "====================================" << endl;
        }
        break;
      }

      case 0:
        running = false;
        break;

      default:
        cout << endl << "Opsi yang anda masukkan tidak valid!" << endl;
        break;
      }
    }
  }

  ClearBST(root);
}

int main() {
  ListJenisPengiriman listJenisPengiriman;
  InitList(listJenisPengiriman);

  ListKurir listKurir;
  InitList(listKurir);

  WarehouseConfig warehouse;
  InitWarehouseConfig(warehouse);

  IdCounters counters;
  InitIdCounters(counters);

  bool configLoaded = false;
  bool jpLoaded = LoadAllData(listJenisPengiriman, listKurir, warehouse,
                              counters, configLoaded, "data");

  if (!jpLoaded) {
    TambahJenisPengiriman(listJenisPengiriman, "Cargo",
                          counters.nextJenisPengirimanId);
    TambahJenisPengiriman(listJenisPengiriman, "Same-Day",
                          counters.nextJenisPengirimanId);
    TambahJenisPengiriman(listJenisPengiriman, "Instant",
                          counters.nextJenisPengirimanId);
    TambahJenisPengiriman(listJenisPengiriman, "Regular",
                          counters.nextJenisPengirimanId);
    TambahJenisPengiriman(listJenisPengiriman, "Express",
                          counters.nextJenisPengirimanId);
    SaveAllData(listJenisPengiriman, listKurir, warehouse, "data");
  } else if (!configLoaded) {
    SaveWarehouseConfig(warehouse, "data");
    cout << endl
         << "[Info] File config.json belum tersedia. Konfigurasi awal gudang "
            "dibuat."
         << endl;
    cout << "Silakan atur lokasi gudang melalui menu 4 (Pengaturan Lokasi "
            "Gudang)."
         << endl;
  }

  bool isRunning = true;

  while (isRunning) {
    cout << endl << "========================================" << endl;
    cout << "              SIMOTE" << endl;
    cout << "       SISTEM OPTIMASI RUTE" << endl;
    cout << "========================================" << endl << endl;
    cout << "1. Manajemen Jenis Pengiriman" << endl;
    cout << "2. Manajemen Kurir" << endl;
    cout << "3. Manajemen Transaksi" << endl;
    cout << "4. Pengaturan Lokasi Gudang" << endl;
    cout << "5. Optimasi Rute Pengiriman" << endl;
    cout << "6. Analisis Jarak Pengiriman (BST)" << endl;
    cout << "0. Keluar" << endl << endl;

    int option = 0;
    if (BacaInt("Pilih Menu: ", option)) {
      switch (option) {
      case 1:
        MenuJenisPengiriman(listJenisPengiriman, listKurir, warehouse,
                            counters);
        break;
      case 2:
        MenuKurir(listJenisPengiriman, listKurir, warehouse, counters);
        break;
      case 3:
        MenuTransaksi(listJenisPengiriman, listKurir, warehouse, counters);
        break;
      case 4:
        MenuPengaturanGudang(warehouse);
        break;
      case 5:
        MenuOptimasiRute(listKurir, warehouse);
        break;
      case 6:
        MenuAnalisisBST(listJenisPengiriman, listKurir, warehouse);
        break;
      case 0:
        SaveAllData(listJenisPengiriman, listKurir, warehouse, "data");
        isRunning = false;
        break;
      default:
        cout << endl << "Opsi yang anda masukkan tidak valid!" << endl;
        break;
      }
    }
  }

  ClearList(listJenisPengiriman);
  ClearList(listKurir);

  return 0;
}
