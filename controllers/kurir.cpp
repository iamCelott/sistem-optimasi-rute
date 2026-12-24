#include "../headers/kurir.h"
#include "../headers/transaksi.h"
#include <iostream>

using namespace std;

/*
   I.S. sembarang
   F.S. Terbentuk list kurir kosong dengan first = Nil dan last = Nil
*/
void createList(ListKurir &L) {
  L.first = Nil;
  L.last = Nil;
}

/*
   I.S. L terdefinisi
   F.S. Mengembalikan true jika list kosong, false jika tidak
*/
bool isEmpty(ListKurir L) {
  return L.first == Nil;
}

/*
   I.S. x terdefinisi
   F.S. Mengembalikan addressKurir hasil alokasi elemen baru dengan info = x
*/
addressKurir alokasi(infotypeKurir x) {
  addressKurir P = new elmKurir;
  P->info = x;
  P->next = Nil;
  P->prev = Nil;
  P->firstTransaksi = Nil;
  return P;
}

/*
   I.S. P terdefinisi
   F.S. Memori elemen P didealokasi dan P = Nil
*/
void dealokasi(addressKurir &P) {
  delete P;
  P = Nil;
}

/*
   I.S. L terdefinisi, P terdefinisi
   F.S. Elemen P disisipkan di akhir list (Insert Last)
*/
void insertLast(ListKurir &L, addressKurir P) {
  if (isEmpty(L)) {
    L.first = P;
    L.last = P;
  } else {
    P->prev = L.last;
    L.last->next = P;
    L.last = P;
  }
}

/*
   I.S. L tidak kosong
   F.S. Elemen pertama dihapus dari list dan disimpan pada P
*/
void deleteFirst(ListKurir &L, addressKurir &P) {
  P = L.first;
  if (L.first != Nil) {
    if (L.first == L.last) {
      L.first = Nil;
      L.last = Nil;
    } else {
      L.first = L.first->next;
      L.first->prev = Nil;
      P->next = Nil;
    }
  }
}

/*
   I.S. L tidak kosong
   F.S. Elemen terakhir dihapus dari list dan disimpan pada P
*/
void deleteLast(ListKurir &L, addressKurir &P) {
  P = L.last;
  if (L.last != Nil) {
    if (L.first == L.last) {
      L.first = Nil;
      L.last = Nil;
    } else {
      L.last = L.last->prev;
      L.last->next = Nil;
      P->prev = Nil;
    }
  }
}

/*
   I.S. L tidak kosong, Prec terdefinisi
   F.S. Elemen setelah Prec dihapus dari list dan disimpan pada P
*/
void deleteAfter(ListKurir &L, addressKurir Prec, addressKurir &P) {
  P = Nil;
  if (Prec != Nil && Prec->next != Nil) {
    P = Prec->next;
    if (P == L.last) {
      deleteLast(L, P);
    } else {
      Prec->next = P->next;
      P->next->prev = Prec;
      P->next = Nil;
      P->prev = Nil;
    }
  }
}

/*
   I.S. L terdefinisi, id terdefinisi
   F.S. Mengembalikan addressKurir dengan info.id == id, atau Nil jika tidak ditemukan
*/
addressKurir findElm(ListKurir L, int id) {
  addressKurir P = L.first;
  addressKurir found = Nil;

  while (P != Nil && found == Nil) {
    if (P->info.id == id) {
      found = P;
    } else {
      P = P->next;
    }
  }

  return found;
}

/*
   I.S. L terdefinisi, nama terdefinisi
   F.S. Mengembalikan addressKurir dengan info.nama == nama, atau Nil jika tidak ditemukan
*/
addressKurir findElmByNama(ListKurir L, string nama) {
  addressKurir P = L.first;
  addressKurir found = Nil;

  while (P != Nil && found == Nil) {
    if (P->info.nama == nama) {
      found = P;
    } else {
      P = P->next;
    }
  }

  return found;
}

/*
   I.S. Pointer P terdefinisi
   F.S. Mengembalikan jumlah node transaksi pada jalur nextKurir milik kurir P
*/
int HitungTransaksi(addressKurir P) {
  if (P == Nil) {
    return 0;
  }

  int count = 0;
  Transaksi *curr = P->firstTransaksi;
  while (curr != Nil) {
    count++;
    curr = curr->nextKurir;
  }
  return count;
}

/*
   I.S. L terdefinisi (mungkin kosong)
   F.S. Seluruh data kurir dicetak ke layar dari first ke last
*/
void printInfo(ListKurir L) {
  addressKurir P = L.first;

  while (P != Nil) {
    cout << "ID               : " << P->info.id << endl;
    cout << "Nama             : " << P->info.nama << endl;
    cout << "Nomor Telepon    : " << P->info.nomorTelepon << endl;
    cout << "Jumlah Transaksi : " << HitungTransaksi(P) << endl;
    cout << "====================================" << endl;
    P = P->next;
  }
}

/*
   I.S. L terdefinisi (mungkin kosong)
   F.S. Seluruh data kurir dicetak ke layar dari last ke first
*/
void printInfoReverse(ListKurir L) {
  addressKurir P = L.last;

  while (P != Nil) {
    cout << "ID               : " << P->info.id << endl;
    cout << "Nama             : " << P->info.nama << endl;
    cout << "Nomor Telepon    : " << P->info.nomorTelepon << endl;
    cout << "Jumlah Transaksi : " << HitungTransaksi(P) << endl;
    cout << "====================================" << endl;
    P = P->prev;
  }
}

/*
   I.S. L terdefinisi (mungkin kosong), nama, nomorTelepon, dan nextId terdefinisi
   F.S. Elemen baru dialokasikan dengan ID unik dan disisipkan dengan insertLast
*/
int TambahKurir(ListKurir &L, string nama, string nomorTelepon, int &nextId) {
  int maxId = 0;
  addressKurir P = L.first;

  while (P != Nil) {
    if (P->info.id > maxId) {
      maxId = P->info.id;
    }
    P = P->next;
  }

  int id = (nextId > maxId) ? nextId : (maxId + 1);
  nextId = id + 1;

  infotypeKurir x = {id, nama, nomorTelepon};
  addressKurir baru = alokasi(x);
  insertLast(L, baru);
  return id;
}

/*
   I.S. L terdefinisi, id, nama, dan nomorTelepon terdefinisi
   F.S. Jika id valid dan unik, elemen baru disisipkan dengan insertLast
*/
bool TambahKurirDenganID(ListKurir &L, int id, string nama,
                         string nomorTelepon) {
  if (id <= 0 || findElm(L, id) != Nil) {
    return false;
  }

  infotypeKurir x = {id, nama, nomorTelepon};
  addressKurir baru = alokasi(x);
  insertLast(L, baru);
  return true;
}

/*
   I.S. L terdefinisi, id, nama, dan nomorTelepon baru terdefinisi
   F.S. Jika id ditemukan, data kurir diperbarui dan mengembalikan true
*/
bool UbahKurir(ListKurir &L, int id, string nama, string nomorTelepon) {
  addressKurir P = findElm(L, id);
  if (P == Nil) {
    return false;
  }

  P->info.nama = nama;
  P->info.nomorTelepon = nomorTelepon;
  return true;
}

/*
   I.S. L terdefinisi, id terdefinisi
   F.S. Jika id ditemukan dan tidak memiliki transaksi, elemen kurir dihapus menggunakan primitif delete
*/
bool HapusKurir(ListKurir &L, int id) {
  addressKurir P = findElm(L, id);
  if (P == Nil || P->firstTransaksi != Nil) {
    return false;
  }

  addressKurir hapus = Nil;
  if (P == L.first) {
    deleteFirst(L, hapus);
  } else if (P == L.last) {
    deleteLast(L, hapus);
  } else {
    deleteAfter(L, P->prev, hapus);
  }

  dealokasi(hapus);
  return true;
}

/*
   I.S. L terdefinisi
   F.S. Seluruh node kurir didealokasi, first = Nil, last = Nil
*/
void ClearList(ListKurir &L) {
  while (!isEmpty(L)) {
    addressKurir P = Nil;
    deleteFirst(L, P);
    P->firstTransaksi = Nil;
    dealokasi(P);
  }
}
