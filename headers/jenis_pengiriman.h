#ifndef JENIS_PENGIRIMAN_H
#define JENIS_PENGIRIMAN_H

#include <string>
using namespace std;

#define Nil nullptr

// Forward declaration untuk MLL Transaksi agar tidak terjadi circular dependency
struct Transaksi;

struct infotypeJP {
  int id;
  string nama;
};

typedef struct elmJP *addressJP;

struct elmJP {
  infotypeJP info;
  addressJP next;
  Transaksi *firstTransaksi;
};

// Sesuai Aturan 2.a: Singly Linked List standar hanya memiliki pointer first (tanpa last)
struct ListJenisPengiriman {
  addressJP first;
};

/*
   I.S. sembarang
   F.S. Terbentuk list jenis pengiriman kosong dengan first = Nil
*/
void createList(ListJenisPengiriman &L);

/*
   I.S. L terdefinisi
   F.S. Mengembalikan true jika list kosong (L.first == Nil), false jika tidak
*/
bool isEmpty(ListJenisPengiriman L);

/*
   I.S. x terdefinisi
   F.S. Mengembalikan addressJP hasil alokasi elemen baru dengan info = x,
        next = Nil, dan firstTransaksi = Nil
*/
addressJP alokasi(infotypeJP x);

/*
   I.S. P terdefinisi
   F.S. Memori elemen yang ditunjuk P didealokasi dan P = Nil
*/
void dealokasi(addressJP &P);

/*
   I.S. L terdefinisi (mungkin kosong), P terdefinisi
   F.S. Elemen P disisipkan sebagai elemen pertama list (Insert First)
*/
void insertFirst(ListJenisPengiriman &L, addressJP P);

/*
   I.S. L tidak kosong
   F.S. Elemen pertama list dihapus dari list dan disimpan pada P
*/
void deleteFirst(ListJenisPengiriman &L, addressJP &P);

/*
   I.S. L tidak kosong, Prec adalah elemen list sebelum elemen yang akan dihapus
   F.S. Elemen setelah Prec dihapus dari list dan disimpan pada P
*/
void deleteAfter(ListJenisPengiriman &L, addressJP Prec, addressJP &P);

/*
   I.S. L terdefinisi, id terdefinisi
   F.S. Mengembalikan addressJP elemen dengan info.id == id, atau Nil jika tidak ditemukan
*/
addressJP findElm(ListJenisPengiriman L, int id);

/*
   I.S. L terdefinisi, nama terdefinisi
   F.S. Mengembalikan addressJP elemen dengan info.nama == nama, atau Nil jika tidak ditemukan
*/
addressJP findElmByNama(ListJenisPengiriman L, string nama);

/*
   I.S. L terdefinisi (mungkin kosong)
   F.S. Seluruh elemen jenis pengiriman ditampilkan ke layar
*/
void printInfo(ListJenisPengiriman L);

/*
   I.S. L terdefinisi (mungkin kosong), nama dan nextId terdefinisi
   F.S. Elemen baru dialokasikan dengan ID unik dan disisipkan di awal list (Insert First)
        Mengembalikan ID jenis pengiriman yang baru dibuat
*/
int TambahJenisPengiriman(ListJenisPengiriman &L, string nama, int &nextId);

/*
   I.S. L terdefinisi, id dan nama terdefinisi (digunakan saat load dari JSON)
   F.S. Jika id belum ada, elemen baru ditambahkan ke list dan mengembalikan true; jika duplikat, false
*/
bool TambahJenisPengirimanDenganID(ListJenisPengiriman &L, int id, string nama);

/*
   I.S. L terdefinisi, id dan nama baru terdefinisi
   F.S. Jika id ditemukan, data jenis pengiriman diperbarui dan mengembalikan true; jika tidak, false
*/
bool UbahJenisPengiriman(ListJenisPengiriman &L, int id, string nama);

/*
   I.S. L terdefinisi, id terdefinisi
   F.S. Jika id ditemukan dan tidak memiliki transaksi (firstTransaksi == Nil),
        elemen dihapus dari list, memori didealokasi, dan mengembalikan true; selain itu false
*/
bool HapusJenisPengiriman(ListJenisPengiriman &L, int id);

/*
   I.S. Pointer P terdefinisi (mungkin Nil)
   F.S. Mengembalikan jumlah node transaksi pada child list P
*/
int HitungTransaksi(addressJP P);

/*
   I.S. L terdefinisi
   F.S. Seluruh node jenis pengiriman beserta child list transaksinya didealokasi, first = Nil
*/
void ClearList(ListJenisPengiriman &L);

#endif
