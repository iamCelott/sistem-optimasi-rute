#ifndef KURIR_H
#define KURIR_H

#include <string>
using namespace std;

// Forward declaration untuk MLL Transaksi agar tidak terjadi circular dependency
struct Transaksi;

struct Kurir {
  int id;
  string nama;
  string nomorTelepon;
  Kurir *next;
  Kurir *prev;
  Transaksi *firstTransaksi;
};

// Doubly Linked List memiliki pointer head dan tail
struct ListKurir {
  Kurir *head;
  Kurir *tail;
};

/* 
   I.S. sembarang
   F.S. Terbentuk list kurir kosong dengan head = nullptr dan tail = nullptr
*/
void InitList(ListKurir &list);

/* 
   I.S. Terdefinisi list kurir L (mungkin kosong), nama, nomorTelepon, dan nextId
   F.S. Elemen baru dialokasikan dengan ID unik, firstTransaksi = nullptr,
        dan dimasukkan sebagai elemen terakhir (Insert Last) pada list.
        Mengembalikan ID kurir yang baru dibuat.
*/
int TambahKurir(ListKurir &list, string nama, string nomorTelepon, int &nextId);

/* 
   I.S. Terdefinisi list kurir L, id, nama, dan nomorTelepon (digunakan saat load dari JSON)
   F.S. Jika id belum ada, elemen baru ditambahkan di akhir list dengan firstTransaksi = nullptr
        dan mengembalikan true; jika duplikat, false
*/
bool TambahKurirDenganID(ListKurir &list, int id, string nama,
                         string nomorTelepon);

/* 
   I.S. List L terdefinisi, id terdefinisi
   F.S. Mengembalikan pointer ke elemen kurir dengan id yang dicari, atau nullptr jika tidak ditemukan
*/
Kurir *CariKurirByID(ListKurir list, int id);

/* 
   I.S. List L terdefinisi, nama terdefinisi
   F.S. Mengembalikan pointer ke elemen kurir dengan nama yang dicari, atau nullptr jika tidak ditemukan
*/
Kurir *CariKurirByNama(ListKurir list, string nama);

/* 
   I.S. Pointer kurir terdefinisi (mungkin nullptr)
   F.S. Mengembalikan jumlah node transaksi pada jalur nextKurir milik kurir
*/
int HitungTransaksi(Kurir *kurir);

/* 
   I.S. List L terdefinisi (mungkin kosong)
   F.S. Menampilkan seluruh data kurir pada list dari head ke tail
*/
void TampilKurir(ListKurir list);

/* 
   I.S. List L terdefinisi (mungkin kosong)
   F.S. Menampilkan seluruh data kurir pada list dari tail ke head
*/
void TampilKurirReverse(ListKurir list);

/* 
   I.S. List L terdefinisi, id terdefinisi, nama dan nomorTelepon baru terdefinisi
   F.S. Jika id ditemukan, data kurir diperbarui dan mengembalikan true. Jika tidak, mengembalikan false
*/
bool UbahKurir(ListKurir &list, int id, string nama, string nomorTelepon);

/* 
   I.S. List L terdefinisi, id terdefinisi
   F.S. Jika id ditemukan dan tidak memiliki transaksi (firstTransaksi == nullptr),
        elemen kurir dihapus dari list, pointer next/prev diperbarui, memori didealokasi,
        dan mengembalikan true. Jika tidak ditemukan atau masih memiliki transaksi, false.
*/
bool HapusKurir(ListKurir &list, int id);

/* 
   I.S. List L terdefinisi
   F.S. Seluruh node kurir didealokasi, head = nullptr, tail = nullptr
        (node transaksi didealokasi melalui ClearList(ListJenisPengiriman) agar tidak terjadi double free)
*/
void ClearList(ListKurir &list);

#endif
