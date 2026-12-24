#include "../headers/bst_jarak.h"
#include "../headers/haversine.h"
#include <iomanip>
#include <iostream>

using namespace std;

/*
   I.S. sembarang
   F.S. Terbentuk BST kosong dengan root = Nil
*/
void createTree(BinTree &root) {
  root = Nil;
}

/*
   I.S. root terdefinisi
   F.S. Mengembalikan true jika tree kosong, false jika tidak
*/
bool isEmpty(BinTree root) {
  return root == Nil;
}

/*
   I.S. jarak dan transaksi terdefinisi
   F.S. Mengembalikan addressBST hasil alokasi node baru
*/
addressBST alokasiBST(double jarak, addressTransaksi transaksi) {
  addressBST P = new NodeBST;
  P->info.jarakDariGudang = jarak;
  P->info.transaksi = transaksi;
  P->left = Nil;
  P->right = Nil;
  return P;
}

/*
   I.S. P terdefinisi
   F.S. Memori node BST yang ditunjuk P didealokasi dan P = Nil
*/
void dealokasiBST(addressBST &P) {
  delete P;
  P = Nil;
}

/*
   I.S. jarakA, idA, jarakB, dan idB terdefinisi
   F.S. Mengembalikan true jika pasangan (jarakA, idA) lebih kecil dari (jarakB, idB)
*/
static bool KurangDari(double jarakA, int idA, double jarakB, int idB) {
  if (jarakA != jarakB) {
    return jarakA < jarakB;
  }
  return idA < idB;
}

/*
   I.S. node, listJP, dan listKurir terdefinisi
   F.S. Mencetak informasi detail transaksi pada node BST beserta jaraknya dari gudang
*/
static void CetakNodeBST(addressBST node, ListJenisPengiriman listJP,
                         ListKurir listKurir) {
  addressTransaksi t = node->info.transaksi;
  addressJP jp = findElm(listJP, t->info.jenisPengirimanId);
  addressKurir kurir = findElm(listKurir, t->info.kurirId);

  string namaJP = (jp != Nil) ? jp->info.nama : "-";
  string namaKurir = (kurir != Nil) ? kurir->info.nama : "-";

  cout << fixed << setprecision(2);
  cout << "Jarak dari Gudang : " << node->info.jarakDariGudang << " KM" << endl;
  cout << "ID Transaksi      : TRX-" << t->info.id << endl;
  cout << "Nama Pelanggan    : " << t->info.namaPelanggan << endl;
  cout << fixed << setprecision(6);
  cout << "Koordinat         : " << t->info.latitude << ", "
       << t->info.longitude << endl;
  cout << "Jenis Pengiriman  : " << namaJP << endl;
  cout << "Kurir             : " << namaKurir << endl;
  cout << "====================================" << endl;
}

/*
   I.S. root terdefinisi, node P terdefinisi
   F.S. Node P disisipkan ke BST sesuai urutan jarakDariGudang
*/
void insertBST(BinTree &root, addressBST P) {
  if (P == Nil || P->info.transaksi == Nil) {
    return;
  }

  if (root == Nil) {
    root = P;
    return;
  }

  if (KurangDari(P->info.jarakDariGudang, P->info.transaksi->info.id,
                 root->info.jarakDariGudang, root->info.transaksi->info.id)) {
    insertBST(root->left, P);
  } else {
    insertBST(root->right, P);
  }
}

/*
   I.S. root, listJP, warehouseLat, dan warehouseLon terdefinisi
   F.S. BST dibangun ulang dari seluruh transaksi pada MLL
*/
void BangunBSTDariMLL(BinTree &root, ListJenisPengiriman listJP,
                      double warehouseLat, double warehouseLon) {
  clearTree(root);

  addressJP currJP = listJP.first;
  while (currJP != Nil) {
    addressTransaksi currT = currJP->firstTransaksi;
    while (currT != Nil) {
      double jarak = Haversine(warehouseLat, warehouseLon, currT->info.latitude,
                               currT->info.longitude);
      addressBST P = alokasiBST(jarak, currT);
      insertBST(root, P);
      currT = currT->nextJenis;
    }
    currJP = currJP->next;
  }
}

/*
   I.S. root, listJP, dan listKurir terdefinisi
   F.S. Menampilkan seluruh transaksi terurut dari jarak terdekat ke terjauh (In-Order)
*/
void inOrder(BinTree root, ListJenisPengiriman listJP, ListKurir listKurir) {
  if (root == Nil) {
    return;
  }

  inOrder(root->left, listJP, listKurir);
  CetakNodeBST(root, listJP, listKurir);
  inOrder(root->right, listJP, listKurir);
}

/*
   I.S. root, listJP, dan listKurir terdefinisi
   F.S. Menampilkan seluruh transaksi secara Pre-Order (root, left, right)
*/
void preOrder(BinTree root, ListJenisPengiriman listJP, ListKurir listKurir) {
  if (root == Nil) {
    return;
  }

  CetakNodeBST(root, listJP, listKurir);
  preOrder(root->left, listJP, listKurir);
  preOrder(root->right, listJP, listKurir);
}

/*
   I.S. root, listJP, dan listKurir terdefinisi
   F.S. Menampilkan seluruh transaksi secara Post-Order (left, right, root)
*/
void postOrder(BinTree root, ListJenisPengiriman listJP, ListKurir listKurir) {
  if (root == Nil) {
    return;
  }

  postOrder(root->left, listJP, listKurir);
  postOrder(root->right, listJP, listKurir);
  CetakNodeBST(root, listJP, listKurir);
}

/*
   I.S. root, listJP, dan listKurir terdefinisi
   F.S. Menampilkan seluruh transaksi terurut dari jarak terjauh ke terdekat (Reverse In-Order)
*/
void reverseInOrder(BinTree root, ListJenisPengiriman listJP,
                    ListKurir listKurir) {
  if (root == Nil) {
    return;
  }

  reverseInOrder(root->right, listJP, listKurir);
  CetakNodeBST(root, listJP, listKurir);
  reverseInOrder(root->left, listJP, listKurir);
}

/*
   I.S. root, listJP, listKurir, dan maxRadiusKm terdefinisi
   F.S. Menampilkan transaksi dengan jarakDariGudang <= maxRadiusKm menggunakan pruning BST
*/
int filterRadius(BinTree root, ListJenisPengiriman listJP, ListKurir listKurir,
                 double maxRadiusKm) {
  if (root == Nil) {
    return 0;
  }

  int count = 0;
  count += filterRadius(root->left, listJP, listKurir, maxRadiusKm);

  if (root->info.jarakDariGudang <= maxRadiusKm) {
    CetakNodeBST(root, listJP, listKurir);
    count++;
    count += filterRadius(root->right, listJP, listKurir, maxRadiusKm);
  }

  return count;
}

/*
   I.S. root terdefinisi
   F.S. Mengembalikan addressBST dengan jarak minimum (leftmost)
*/
addressBST findMin(BinTree root) {
  if (root == Nil) {
    return Nil;
  }
  addressBST curr = root;
  while (curr->left != Nil) {
    curr = curr->left;
  }
  return curr;
}

/*
   I.S. root terdefinisi
   F.S. Mengembalikan addressBST dengan jarak maksimum (rightmost)
*/
addressBST findMax(BinTree root) {
  if (root == Nil) {
    return Nil;
  }
  addressBST curr = root;
  while (curr->right != Nil) {
    curr = curr->right;
  }
  return curr;
}

/*
   I.S. root, jarak, dan transaksiId terdefinisi
   F.S. Menghapus node dari BST (0, 1, atau 2 anak) tanpa menghapus node Transaksi MLL
*/
bool deleteBST(BinTree &root, double jarak, int transaksiId) {
  if (root == Nil) {
    return false;
  }

  if (root->info.transaksi->info.id == transaksiId &&
      root->info.jarakDariGudang == jarak) {
    if (root->left == Nil && root->right == Nil) {
      dealokasiBST(root);
    } else if (root->left == Nil) {
      addressBST temp = root;
      root = root->right;
      dealokasiBST(temp);
    } else if (root->right == Nil) {
      addressBST temp = root;
      root = root->left;
      dealokasiBST(temp);
    } else {
      addressBST successor = findMin(root->right);
      root->info = successor->info;
      deleteBST(root->right, successor->info.jarakDariGudang,
                successor->info.transaksi->info.id);
    }
    return true;
  }

  if (KurangDari(jarak, transaksiId, root->info.jarakDariGudang,
                 root->info.transaksi->info.id)) {
    return deleteBST(root->left, jarak, transaksiId);
  }
  return deleteBST(root->right, jarak, transaksiId);
}

/*
   I.S. root terdefinisi
   F.S. Seluruh node BST didealokasi, root = Nil
*/
void clearTree(BinTree &root) {
  if (root == Nil) {
    return;
  }
  clearTree(root->left);
  clearTree(root->right);
  dealokasiBST(root);
}
