#include "../headers/bst_jarak.h"
#include "../headers/haversine.h"
#include <iomanip>
#include <iostream>

using namespace std;

/* 
   I.S. sembarang
   F.S. Terbentuk BST kosong dengan root = nullptr
*/
void InitBST(BSTJarakNode *&root) {
  root = nullptr;
}

static bool KurangDari(double jarakA, int idA, double jarakB, int idB) {
  if (jarakA != jarakB) {
    return jarakA < jarakB;
  }
  return idA < idB;
}

static void CetakNodeBST(BSTJarakNode *node, ListJenisPengiriman listJP,
                         ListKurir listKurir) {
  Transaksi *t = node->transaksi;
  JenisPengiriman *jp = CariJenisPengirimanByID(listJP, t->jenisPengirimanId);
  Kurir *kurir = CariKurirByID(listKurir, t->kurirId);

  string namaJP = (jp != nullptr) ? jp->nama : "-";
  string namaKurir = (kurir != nullptr) ? kurir->nama : "-";

  cout << fixed << setprecision(2);
  cout << "Jarak dari Gudang : " << node->jarakDariGudang << " KM" << endl;
  cout << "ID Transaksi      : TRX-" << t->id << endl;
  cout << "Nama Pelanggan    : " << t->namaPelanggan << endl;
  cout << fixed << setprecision(6);
  cout << "Koordinat         : " << t->latitude << ", " << t->longitude
       << endl;
  cout << "Jenis Pengiriman  : " << namaJP << endl;
  cout << "Kurir             : " << namaKurir << endl;
  cout << "====================================" << endl;
}

/* 
   I.S. root terdefinisi, jarak dan pointer transaksi terdefinisi
   F.S. Node baru disisipkan ke BST sesuai urutan jarakDariGudang
*/
void InsertBST(BSTJarakNode *&root, double jarak, Transaksi *transaksi) {
  if (transaksi == nullptr) {
    return;
  }

  if (root == nullptr) {
    root = new BSTJarakNode{jarak, transaksi, nullptr, nullptr};
    return;
  }

  if (KurangDari(jarak, transaksi->id, root->jarakDariGudang,
                 root->transaksi->id)) {
    InsertBST(root->left, jarak, transaksi);
  } else {
    InsertBST(root->right, jarak, transaksi);
  }
}

/* 
   I.S. root, listJP, warehouseLat, dan warehouseLon terdefinisi
   F.S. BST dibangun ulang dari seluruh transaksi pada MLL
*/
void BangunBSTDariMLL(BSTJarakNode *&root, ListJenisPengiriman listJP,
                      double warehouseLat, double warehouseLon) {
  ClearBST(root);

  JenisPengiriman *currJP = listJP.head;
  while (currJP != nullptr) {
    Transaksi *currT = currJP->firstTransaksi;
    while (currT != nullptr) {
      double jarak = Haversine(warehouseLat, warehouseLon, currT->latitude,
                               currT->longitude);
      InsertBST(root, jarak, currT);
      currT = currT->nextJenis;
    }
    currJP = currJP->next;
  }
}

/* 
   I.S. root, listJP, dan listKurir terdefinisi
   F.S. Menampilkan seluruh transaksi terurut dari jarak terdekat ke terjauh
*/
void TampilInOrderBST(BSTJarakNode *root, ListJenisPengiriman listJP,
                      ListKurir listKurir) {
  if (root == nullptr) {
    return;
  }

  TampilInOrderBST(root->left, listJP, listKurir);
  CetakNodeBST(root, listJP, listKurir);
  TampilInOrderBST(root->right, listJP, listKurir);
}

/* 
   I.S. root, listJP, dan listKurir terdefinisi
   F.S. Menampilkan seluruh transaksi terurut dari jarak terjauh ke terdekat
*/
void TampilReverseInOrderBST(BSTJarakNode *root, ListJenisPengiriman listJP,
                             ListKurir listKurir) {
  if (root == nullptr) {
    return;
  }

  TampilReverseInOrderBST(root->right, listJP, listKurir);
  CetakNodeBST(root, listJP, listKurir);
  TampilReverseInOrderBST(root->left, listJP, listKurir);
}

/* 
   I.S. root, listJP, listKurir, dan maxRadiusKm terdefinisi
   F.S. Menampilkan transaksi dengan jarakDariGudang <= maxRadiusKm menggunakan pruning BST
*/
int TampilFilterRadiusBST(BSTJarakNode *root, ListJenisPengiriman listJP,
                          ListKurir listKurir, double maxRadiusKm) {
  if (root == nullptr) {
    return 0;
  }

  int count = 0;
  count += TampilFilterRadiusBST(root->left, listJP, listKurir, maxRadiusKm);

  if (root->jarakDariGudang <= maxRadiusKm) {
    CetakNodeBST(root, listJP, listKurir);
    count++;
    count += TampilFilterRadiusBST(root->right, listJP, listKurir, maxRadiusKm);
  }

  return count;
}

/* 
   I.S. root terdefinisi
   F.S. Mengembalikan node dengan jarak minimum (leftmost)
*/
BSTJarakNode *FindMinBST(BSTJarakNode *root) {
  if (root == nullptr) {
    return nullptr;
  }
  BSTJarakNode *curr = root;
  while (curr->left != nullptr) {
    curr = curr->left;
  }
  return curr;
}

/* 
   I.S. root terdefinisi
   F.S. Mengembalikan node dengan jarak maksimum (rightmost)
*/
BSTJarakNode *FindMaxBST(BSTJarakNode *root) {
  if (root == nullptr) {
    return nullptr;
  }
  BSTJarakNode *curr = root;
  while (curr->right != nullptr) {
    curr = curr->right;
  }
  return curr;
}

/* 
   I.S. root, jarak, dan transaksiId terdefinisi
   F.S. Menghapus node dari BST (0, 1, atau 2 anak) tanpa menghapus node Transaksi MLL
*/
bool HapusNodeBST(BSTJarakNode *&root, double jarak, int transaksiId) {
  if (root == nullptr) {
    return false;
  }

  if (root->transaksi->id == transaksiId && root->jarakDariGudang == jarak) {
    if (root->left == nullptr && root->right == nullptr) {
      delete root;
      root = nullptr;
    } else if (root->left == nullptr) {
      BSTJarakNode *temp = root;
      root = root->right;
      delete temp;
    } else if (root->right == nullptr) {
      BSTJarakNode *temp = root;
      root = root->left;
      delete temp;
    } else {
      BSTJarakNode *successor = FindMinBST(root->right);
      root->jarakDariGudang = successor->jarakDariGudang;
      root->transaksi = successor->transaksi;
      HapusNodeBST(root->right, successor->jarakDariGudang,
                   successor->transaksi->id);
    }
    return true;
  }

  if (KurangDari(jarak, transaksiId, root->jarakDariGudang,
                 root->transaksi->id)) {
    return HapusNodeBST(root->left, jarak, transaksiId);
  }
  return HapusNodeBST(root->right, jarak, transaksiId);
}

/* 
   I.S. root terdefinisi
   F.S. Seluruh node BST didealokasi, root = nullptr
*/
void ClearBST(BSTJarakNode *&root) {
  if (root == nullptr) {
    return;
  }
  ClearBST(root->left);
  ClearBST(root->right);
  delete root;
  root = nullptr;
}
