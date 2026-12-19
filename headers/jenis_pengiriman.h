#ifndef JENIS_PENGIRIMAN_H
#define JENIS_PENGIRIMAN_H

#include <string>
using namespace std;

// Forward declaration untuk MLL Transaksi agar tidak terjadi circular dependency
struct Transaksi;

struct JenisPengiriman {
  int id;
  string nama;
  JenisPengiriman *next;
  Transaksi *firstTransaksi;
};

// Sesuai Aturan 2.a: Singly Linked List standar hanya memiliki pointer head (tanpa tail/last)
struct ListJenisPengiriman {
  JenisPengiriman *head;
};

/* 
   I.S. sembarang
   F.S. Terbentuk list jenis pengiriman kosong dengan head = nullptr
*/
void InitList(ListJenisPengiriman &list);

/* 
   I.S. Terdefinisi list jenis pengiriman L (mungkin kosong), nama, dan nextId
   F.S. Elemen baru dialokasikan dengan ID unik, firstTransaksi = nullptr, dan disisipkan di awal list (Insert First)
   Mengembalikan ID jenis pengiriman yang baru dibuat
*/
int TambahJenisPengiriman(ListJenisPengiriman &list, string nama, int &nextId);

/* 
   I.S. Terdefinisi list jenis pengiriman L, id, dan nama (digunakan saat load dari JSON)
   F.S. Jika id belum ada, elemen baru ditambahkan ke list dan mengembalikan true; jika duplikat, false
*/
bool TambahJenisPengirimanDenganID(ListJenisPengiriman &list, int id,
                                   string nama);

/* 
   I.S. List L terdefinisi, id terdefinisi
   F.S. Mengembalikan pointer ke elemen dengan id yang dicari, atau nullptr jika tidak ditemukan
*/
JenisPengiriman *CariJenisPengirimanByID(ListJenisPengiriman list, int id);

/* 
   I.S. List L terdefinisi, nama terdefinisi
   F.S. Mengembalikan pointer ke elemen dengan nama yang dicari, atau nullptr jika tidak ditemukan
*/
JenisPengiriman *CariJenisPengirimanByNama(ListJenisPengiriman list,
                                           string nama);

/* 
   I.S. List L terdefinisi (mungkin kosong)
   F.S. Seluruh elemen jenis pengiriman ditampilkan ke layar
*/
void TampilJenisPengiriman(ListJenisPengiriman list);

/* 
   I.S. List L terdefinisi, id dan nama baru terdefinisi
   F.S. Jika id ditemukan, data jenis pengiriman diperbarui dan mengembalikan true. Jika tidak, false
*/
bool UbahJenisPengiriman(ListJenisPengiriman &list, int id, string nama);

/* 
   I.S. List L terdefinisi, id terdefinisi
   F.S. Jika id ditemukan dan tidak memiliki transaksi (firstTransaksi == nullptr),
        elemen dihapus dari list, memori didealokasi, dan mengembalikan true. Jika tidak ditemukan atau masih memiliki transaksi, false
*/
bool HapusJenisPengiriman(ListJenisPengiriman &list, int id);

/* 
   I.S. Pointer jenisPengiriman terdefinisi (mungkin nullptr)
   F.S. Mengembalikan jumlah node transaksi pada child list jenisPengiriman
*/
int HitungTransaksi(JenisPengiriman *jenisPengiriman);

/* 
   I.S. List L terdefinisi
   F.S. Seluruh node jenis pengiriman beserta child list transaksinya didealokasi, head = nullptr
*/
void ClearList(ListJenisPengiriman &list);

#endif
