#ifndef KURIR_H
#define KURIR_H

#include <string>
using namespace std;

#define Nil nullptr

// Forward declaration untuk MLL Transaksi agar tidak terjadi circular dependency
struct Transaksi;

struct infotypeKurir {
  int id;
  string nama;
  string nomorTelepon;
};

typedef struct elmKurir *addressKurir;

struct elmKurir {
  infotypeKurir info;
  addressKurir next;
  addressKurir prev;
  Transaksi *firstTransaksi;
};

// Doubly Linked List standar memiliki pointer first dan last
struct ListKurir {
  addressKurir first;
  addressKurir last;
};

/*
   I.S. sembarang
   F.S. Terbentuk list kurir kosong dengan first = Nil dan last = Nil
*/
void createList(ListKurir &L);

/*
   I.S. L terdefinisi
   F.S. Mengembalikan true jika list kosong (first == Nil), false jika tidak
*/
bool isEmpty(ListKurir L);

/*
   I.S. x terdefinisi
   F.S. Mengembalikan addressKurir hasil alokasi elemen baru dengan info = x
*/
addressKurir alokasi(infotypeKurir x);

/*
   I.S. P terdefinisi
   F.S. Memori elemen yang ditunjuk P didealokasi dan P = Nil
*/
void dealokasi(addressKurir &P);

/*
   I.S. L terdefinisi (mungkin kosong), P terdefinisi
   F.S. Elemen P disisipkan sebagai elemen terakhir list (Insert Last)
*/
void insertLast(ListKurir &L, addressKurir P);

/*
   I.S. L tidak kosong
   F.S. Elemen pertama list dihapus dan disimpan pada P
*/
void deleteFirst(ListKurir &L, addressKurir &P);

/*
   I.S. L tidak kosong
   F.S. Elemen terakhir list dihapus dan disimpan pada P
*/
void deleteLast(ListKurir &L, addressKurir &P);

/*
   I.S. L tidak kosong, Prec adalah elemen list sebelum elemen yang akan dihapus
   F.S. Elemen setelah Prec dihapus dari list dan disimpan pada P
*/
void deleteAfter(ListKurir &L, addressKurir Prec, addressKurir &P);

/*
   I.S. L terdefinisi, id terdefinisi
   F.S. Mengembalikan addressKurir dengan info.id == id, atau Nil jika tidak ditemukan
*/
addressKurir findElm(ListKurir L, int id);

/*
   I.S. L terdefinisi, nama terdefinisi
   F.S. Mengembalikan addressKurir dengan info.nama == nama, atau Nil jika tidak ditemukan
*/
addressKurir findElmByNama(ListKurir L, string nama);

/*
   I.S. Pointer P terdefinisi (mungkin Nil)
   F.S. Mengembalikan jumlah node transaksi pada jalur nextKurir milik kurir P
*/
int HitungTransaksi(addressKurir P);

/*
   I.S. L terdefinisi (mungkin kosong)
   F.S. Seluruh data kurir dicetak ke layar dari first ke last
*/
void printInfo(ListKurir L);

/*
   I.S. L terdefinisi (mungkin kosong)
   F.S. Seluruh data kurir dicetak ke layar dari last ke first
*/
void printInfoReverse(ListKurir L);

/*
   I.S. L terdefinisi, nama, nomorTelepon, dan nextId terdefinisi
   F.S. Elemen baru dialokasikan dengan ID unik dan disisipkan dengan insertLast
*/
int TambahKurir(ListKurir &L, string nama, string nomorTelepon, int &nextId);

/*
   I.S. L terdefinisi, id, nama, dan nomorTelepon terdefinisi (digunakan saat load dari JSON)
   F.S. Jika id belum ada, elemen baru disisipkan dengan insertLast dan mengembalikan true
*/
bool TambahKurirDenganID(ListKurir &L, int id, string nama, string nomorTelepon);

/*
   I.S. L terdefinisi, id, nama, dan nomorTelepon baru terdefinisi
   F.S. Jika id ditemukan, data kurir diperbarui dan mengembalikan true; jika tidak, false
*/
bool UbahKurir(ListKurir &L, int id, string nama, string nomorTelepon);

/*
   I.S. L terdefinisi, id terdefinisi
   F.S. Jika id ditemukan dan tidak memiliki transaksi, elemen kurir dihapus dan didealokasi
*/
bool HapusKurir(ListKurir &L, int id);

/*
   I.S. L terdefinisi
   F.S. Seluruh node kurir didealokasi, first = Nil, last = Nil
*/
void ClearList(ListKurir &L);

#endif
