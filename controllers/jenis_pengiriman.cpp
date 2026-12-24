#include "../headers/jenis_pengiriman.h"
#include "../headers/transaksi.h"
#include <iostream>

using namespace std;

/*
   I.S. sembarang
   F.S. Terbentuk list jenis pengiriman kosong dengan first = Nil
*/
void createList(ListJenisPengiriman &L) {
  L.first = Nil;
}

/*
   I.S. L terdefinisi
   F.S. Mengembalikan true jika list kosong, false jika tidak
*/
bool isEmpty(ListJenisPengiriman L) {
  return L.first == Nil;
}

/*
   I.S. x terdefinisi
   F.S. Mengembalikan addressJP hasil alokasi elemen baru dengan info = x
*/
addressJP alokasi(infotypeJP x) {
  addressJP P = new elmJP;
  P->info = x;
  P->next = Nil;
  P->firstTransaksi = Nil;
  return P;
}

/*
   I.S. P terdefinisi
   F.S. Memori elemen P didealokasi dan P = Nil
*/
void dealokasi(addressJP &P) {
  delete P;
  P = Nil;
}

/*
   I.S. L terdefinisi, P terdefinisi
   F.S. Elemen P disisipkan sebagai elemen pertama list (Insert First)
*/
void insertFirst(ListJenisPengiriman &L, addressJP P) {
  P->next = L.first;
  L.first = P;
}

/*
   I.S. L tidak kosong
   F.S. Elemen pertama dihapus dari list dan disimpan di P
*/
void deleteFirst(ListJenisPengiriman &L, addressJP &P) {
  P = L.first;
  if (L.first != Nil) {
    L.first = L.first->next;
    P->next = Nil;
  }
}

/*
   I.S. L tidak kosong, Prec terdefinisi
   F.S. Elemen setelah Prec dihapus dari list dan disimpan di P
*/
void deleteAfter(ListJenisPengiriman &L, addressJP Prec, addressJP &P) {
  (void)L;
  P = Nil;
  if (Prec != Nil && Prec->next != Nil) {
    P = Prec->next;
    Prec->next = P->next;
    P->next = Nil;
  }
}

/*
   I.S. L terdefinisi, id terdefinisi
   F.S. Mengembalikan addressJP dengan info.id == id, atau Nil jika tidak ditemukan
*/
addressJP findElm(ListJenisPengiriman L, int id) {
  addressJP P = L.first;
  addressJP found = Nil;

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
   F.S. Mengembalikan addressJP dengan info.nama == nama, atau Nil jika tidak ditemukan
*/
addressJP findElmByNama(ListJenisPengiriman L, string nama) {
  addressJP P = L.first;
  addressJP found = Nil;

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
   F.S. Mengembalikan jumlah transaksi pada child list P
*/
int HitungTransaksi(addressJP P) {
  if (P == Nil) {
    return 0;
  }

  int count = 0;
  Transaksi *curr = P->firstTransaksi;
  while (curr != Nil) {
    count++;
    curr = curr->nextJenis;
  }
  return count;
}

/*
   I.S. L terdefinisi (mungkin kosong)
   F.S. Seluruh elemen pada list ditampilkan ke layar
*/
void printInfo(ListJenisPengiriman L) {
  addressJP P = L.first;

  while (P != Nil) {
    cout << "ID               : " << P->info.id << endl;
    cout << "Nama             : " << P->info.nama << endl;
    cout << "Jumlah Transaksi : " << HitungTransaksi(P) << endl;
    cout << "====================================" << endl;
    P = P->next;
  }
}

/*
   I.S. L terdefinisi (mungkin kosong), nama dan nextId terdefinisi
   F.S. Elemen baru dialokasikan dengan ID unik dan disisipkan dengan insertFirst
*/
int TambahJenisPengiriman(ListJenisPengiriman &L, string nama, int &nextId) {
  int maxId = 0;
  addressJP P = L.first;

  while (P != Nil) {
    if (P->info.id > maxId) {
      maxId = P->info.id;
    }
    P = P->next;
  }

  int id = (nextId > maxId) ? nextId : (maxId + 1);
  nextId = id + 1;

  infotypeJP x = {id, nama};
  addressJP baru = alokasi(x);
  insertFirst(L, baru);
  return id;
}

/*
   I.S. L terdefinisi, id dan nama terdefinisi
   F.S. Jika id valid dan unik, elemen baru disisipkan di akhir list untuk menjaga urutan JSON
*/
bool TambahJenisPengirimanDenganID(ListJenisPengiriman &L, int id,
                                   string nama) {
  if (id <= 0 || findElm(L, id) != Nil) {
    return false;
  }

  infotypeJP x = {id, nama};
  addressJP baru = alokasi(x);

  if (isEmpty(L)) {
    L.first = baru;
  } else {
    addressJP last = L.first;
    while (last->next != Nil) {
      last = last->next;
    }
    last->next = baru;
  }

  return true;
}

/*
   I.S. L terdefinisi, id dan nama baru terdefinisi
   F.S. Jika id ditemukan, nama diperbarui dan mengembalikan true; jika tidak, false
*/
bool UbahJenisPengiriman(ListJenisPengiriman &L, int id, string nama) {
  addressJP P = findElm(L, id);
  if (P == Nil) {
    return false;
  }

  P->info.nama = nama;
  return true;
}

/*
   I.S. L terdefinisi, id terdefinisi
   F.S. Elemen dengan ID tersebut dihapus menggunakan deleteFirst/deleteAfter jika tidak memiliki transaksi
*/
bool HapusJenisPengiriman(ListJenisPengiriman &L, int id) {
  addressJP curr = L.first;
  addressJP prec = Nil;
  bool found = false;

  while (curr != Nil && !found) {
    if (curr->info.id == id) {
      found = true;
    } else {
      prec = curr;
      curr = curr->next;
    }
  }

  if (!found || curr->firstTransaksi != Nil) {
    return false;
  }

  addressJP hapus = Nil;
  if (prec == Nil) {
    deleteFirst(L, hapus);
  } else {
    deleteAfter(L, prec, hapus);
  }
  dealokasi(hapus);
  return true;
}

/*
   I.S. L terdefinisi
   F.S. Seluruh node jenis pengiriman dan seluruh child list transaksi didealokasi
*/
void ClearList(ListJenisPengiriman &L) {
  while (!isEmpty(L)) {
    addressJP P = Nil;
    deleteFirst(L, P);
    ClearTransaksi(P);
    dealokasi(P);
  }
}
