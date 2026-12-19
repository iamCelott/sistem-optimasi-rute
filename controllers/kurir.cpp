#include "../headers/kurir.h"
#include "../headers/transaksi.h"
#include <iostream>

using namespace std;

/* 
   I.S. sembarang
   F.S. Terbentuk list kurir kosong dengan head = nullptr dan tail = nullptr
*/
void InitList(ListKurir &list) {
  list.head = nullptr;
  list.tail = nullptr;
}

/* 
   I.S. Terdefinisi list kurir L (mungkin kosong), nama, nomorTelepon, dan nextId
   F.S. Elemen baru dialokasikan dengan ID unik, firstTransaksi = nullptr,
        dan dimasukkan di akhir list (Insert Last). Mengembalikan ID kurir yang baru dibuat.
*/
int TambahKurir(ListKurir &list, string nama, string nomorTelepon, int &nextId) {
  int maxId = 0;
  Kurir *curr = list.head;

  while (curr != nullptr) {
    if (curr->id > maxId) {
      maxId = curr->id;
    }
    curr = curr->next;
  }

  int id = (nextId > maxId) ? nextId : (maxId + 1);
  nextId = id + 1;

  Kurir *baru = new Kurir{id, nama, nomorTelepon, nullptr, nullptr, nullptr};

  if (list.head == nullptr) {
    list.head = baru;
    list.tail = baru;
  } else {
    baru->prev = list.tail;
    list.tail->next = baru;
    list.tail = baru;
  }

  return id;
}

/* 
   I.S. Terdefinisi list kurir L, id, nama, dan nomorTelepon
   F.S. Jika id valid dan unik, elemen baru dimasukkan di akhir list dengan firstTransaksi = nullptr
        dan mengembalikan true; jika tidak, false
*/
bool TambahKurirDenganID(ListKurir &list, int id, string nama,
                         string nomorTelepon) {
  if (id <= 0 || CariKurirByID(list, id) != nullptr) {
    return false;
  }

  Kurir *baru = new Kurir{id, nama, nomorTelepon, nullptr, nullptr, nullptr};

  if (list.head == nullptr) {
    list.head = baru;
    list.tail = baru;
  } else {
    baru->prev = list.tail;
    list.tail->next = baru;
    list.tail = baru;
  }

  return true;
}

/* 
   I.S. List L terdefinisi, id terdefinisi
   F.S. Mengembalikan pointer ke elemen kurir dengan id yang dicari, atau nullptr jika tidak ditemukan
*/
Kurir *CariKurirByID(ListKurir list, int id) {
  Kurir *current = list.head;
  Kurir *found = nullptr;

  while (current != nullptr && found == nullptr) {
    if (current->id == id) {
      found = current;
    } else {
      current = current->next;
    }
  }

  return found;
}

/* 
   I.S. List L terdefinisi, nama terdefinisi
   F.S. Mengembalikan pointer ke elemen kurir dengan nama yang dicari, atau nullptr jika tidak ditemukan
*/
Kurir *CariKurirByNama(ListKurir list, string nama) {
  Kurir *current = list.head;
  Kurir *found = nullptr;

  while (current != nullptr && found == nullptr) {
    if (current->nama == nama) {
      found = current;
    } else {
      current = current->next;
    }
  }

  return found;
}

/* 
   I.S. Pointer kurir terdefinisi
   F.S. Mengembalikan jumlah node transaksi pada jalur nextKurir milik kurir
*/
int HitungTransaksi(Kurir *kurir) {
  if (kurir == nullptr) {
    return 0;
  }

  int count = 0;
  Transaksi *curr = kurir->firstTransaksi;
  while (curr != nullptr) {
    count++;
    curr = curr->nextKurir;
  }
  return count;
}

/* 
   I.S. List L terdefinisi (mungkin kosong)
   F.S. Seluruh data kurir pada list dicetak ke layar dari head ke tail
*/
void TampilKurir(ListKurir list) {
  Kurir *current = list.head;

  while (current != nullptr) {
    cout << "ID               : " << current->id << endl;
    cout << "Nama             : " << current->nama << endl;
    cout << "Nomor Telepon    : " << current->nomorTelepon << endl;
    cout << "Jumlah Transaksi : " << HitungTransaksi(current) << endl;
    cout << "====================================" << endl;

    current = current->next;
  }
}

/* 
   I.S. List L terdefinisi (mungkin kosong)
   F.S. Seluruh data kurir pada list dicetak ke layar dari tail ke head
*/
void TampilKurirReverse(ListKurir list) {
  Kurir *current = list.tail;

  while (current != nullptr) {
    cout << "ID               : " << current->id << endl;
    cout << "Nama             : " << current->nama << endl;
    cout << "Nomor Telepon    : " << current->nomorTelepon << endl;
    cout << "Jumlah Transaksi : " << HitungTransaksi(current) << endl;
    cout << "====================================" << endl;

    current = current->prev;
  }
}

/* 
   I.S. List L terdefinisi, id, nama, dan nomorTelepon baru terdefinisi
   F.S. Jika id ditemukan, data kurir diperbarui dan mengembalikan true. Jika tidak, mengembalikan false
*/
bool UbahKurir(ListKurir &list, int id, string nama, string nomorTelepon) {
  Kurir *kurir = CariKurirByID(list, id);

  if (kurir == nullptr) {
    return false;
  }

  kurir->nama = nama;
  kurir->nomorTelepon = nomorTelepon;

  return true;
}

/* 
   I.S. List L terdefinisi, id terdefinisi
   F.S. Jika id ditemukan dan tidak memiliki transaksi (firstTransaksi == nullptr),
        elemen kurir dihapus dari list, pointer next/prev diperbarui, memori didealokasi, dan mengembalikan true.
        Jika tidak ditemukan atau masih memiliki transaksi, false.
*/
bool HapusKurir(ListKurir &list, int id) {
  Kurir *kurir = CariKurirByID(list, id);

  if (kurir == nullptr || kurir->firstTransaksi != nullptr) {
    return false;
  }

  if (kurir->prev != nullptr) {
    kurir->prev->next = kurir->next;
  } else {
    list.head = kurir->next;
  }

  if (kurir->next != nullptr) {
    kurir->next->prev = kurir->prev;
  } else {
    list.tail = kurir->prev;
  }

  delete kurir;
  return true;
}

/* 
   I.S. List L terdefinisi
   F.S. Seluruh node kurir didealokasi, head = nullptr, tail = nullptr
*/
void ClearList(ListKurir &list) {
  Kurir *curr = list.head;
  while (curr != nullptr) {
    curr->firstTransaksi = nullptr;
    Kurir *next = curr->next;
    delete curr;
    curr = next;
  }
  list.head = nullptr;
  list.tail = nullptr;
}
