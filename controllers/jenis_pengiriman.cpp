#include "../headers/jenis_pengiriman.h"
#include "../headers/transaksi.h"
#include <iostream>

using namespace std;

/* 
   I.S. sembarang
   F.S. List terinisialisasi dengan head = nullptr
*/
void InitList(ListJenisPengiriman &list) {
  list.head = nullptr;
}

/* 
   I.S. List L terdefinisi (mungkin kosong), nama dan nextId terdefinisi
   F.S. Elemen baru dialokasikan dengan ID unik, firstTransaksi = nullptr,
        dan disisipkan di awal list (Insert First). Mengembalikan ID yang dibuat.
*/
int TambahJenisPengiriman(ListJenisPengiriman &list, string nama, int &nextId) {
  int maxId = 0;
  JenisPengiriman *curr = list.head;

  while (curr != nullptr) {
    if (curr->id > maxId) {
      maxId = curr->id;
    }
    curr = curr->next;
  }

  int id = (nextId > maxId) ? nextId : (maxId + 1);
  nextId = id + 1;

  JenisPengiriman *baru = new JenisPengiriman{id, nama, list.head, nullptr};
  list.head = baru;
  return id;
}

/* 
   I.S. List L terdefinisi, id dan nama terdefinisi
   F.S. Jika id valid dan unik, elemen baru disisipkan di akhir list (untuk mempertahankan urutan JSON)
        dengan firstTransaksi = nullptr dan mengembalikan true. Jika tidak, false.
*/
bool TambahJenisPengirimanDenganID(ListJenisPengiriman &list, int id,
                                   string nama) {
  if (id <= 0 || CariJenisPengirimanByID(list, id) != nullptr) {
    return false;
  }

  JenisPengiriman *baru = new JenisPengiriman{id, nama, nullptr, nullptr};

  if (list.head == nullptr) {
    list.head = baru;
  } else {
    JenisPengiriman *curr = list.head;
    while (curr->next != nullptr) {
      curr = curr->next;
    }
    curr->next = baru;
  }

  return true;
}

/* 
   I.S. List L terdefinisi, id terdefinisi
   F.S. Mengembalikan pointer ke elemen jenis pengiriman yang dicari, atau nullptr jika tidak ditemukan
*/
JenisPengiriman *CariJenisPengirimanByID(ListJenisPengiriman list, int id) {
  JenisPengiriman *current = list.head;
  JenisPengiriman *found = nullptr;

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
   F.S. Mengembalikan pointer ke elemen dengan nama yang dicari, atau nullptr jika tidak ditemukan
*/
JenisPengiriman *CariJenisPengirimanByNama(ListJenisPengiriman list,
                                           string nama) {
  JenisPengiriman *current = list.head;
  JenisPengiriman *found = nullptr;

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
   I.S. Pointer jenisPengiriman terdefinisi
   F.S. Mengembalikan jumlah transaksi pada child list jenisPengiriman
*/
int HitungTransaksi(JenisPengiriman *jenisPengiriman) {
  if (jenisPengiriman == nullptr) {
    return 0;
  }

  int count = 0;
  Transaksi *curr = jenisPengiriman->firstTransaksi;
  while (curr != nullptr) {
    count++;
    curr = curr->nextJenis;
  }
  return count;
}

/* 
   I.S. List L terdefinisi (mungkin kosong)
   F.S. Semua elemen pada list ditampilkan ke layar
*/
void TampilJenisPengiriman(ListJenisPengiriman list) {
  JenisPengiriman *current = list.head;

  while (current != nullptr) {
    cout << "ID               : " << current->id << endl;
    cout << "Nama             : " << current->nama << endl;
    cout << "Jumlah Transaksi : " << HitungTransaksi(current) << endl;
    cout << "====================================" << endl;

    current = current->next;
  }
}

/* 
   I.S. List L terdefinisi, id dan nama baru terdefinisi
   F.S. Jika ID ditemukan, nama diperbarui dan mengembalikan true. Jika tidak, mengembalikan false
*/
bool UbahJenisPengiriman(ListJenisPengiriman &list, int id, string nama) {
  JenisPengiriman *jenisPengiriman = CariJenisPengirimanByID(list, id);

  if (jenisPengiriman == nullptr) {
    return false;
  }

  jenisPengiriman->nama = nama;
  return true;
}

/* 
   I.S. List L terdefinisi, id terdefinisi
   F.S. Elemen dengan ID tersebut dihapus dari list dan didealokasi jika ditemukan
        dan tidak memiliki transaksi (firstTransaksi == nullptr).
*/
bool HapusJenisPengiriman(ListJenisPengiriman &list, int id) {
  JenisPengiriman *current = list.head;
  JenisPengiriman *prev = nullptr;
  bool found = false;

  while (current != nullptr && !found) {
    if (current->id == id) {
      found = true;
    } else {
      prev = current;
      current = current->next;
    }
  }

  if (!found || current->firstTransaksi != nullptr) {
    return false;
  }

  if (prev == nullptr) {
    list.head = current->next;
  } else {
    prev->next = current->next;
  }

  delete current;
  return true;
}

/* 
   I.S. List L terdefinisi
   F.S. Seluruh node jenis pengiriman dan seluruh child list transaksi didealokasi
*/
void ClearList(ListJenisPengiriman &list) {
  JenisPengiriman *curr = list.head;
  while (curr != nullptr) {
    ClearTransaksi(curr);
    JenisPengiriman *next = curr->next;
    delete curr;
    curr = next;
  }
  list.head = nullptr;
}
