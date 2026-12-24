#ifndef BST_JARAK_H
#define BST_JARAK_H

#include "jenis_pengiriman.h"
#include "kurir.h"
#include "transaksi.h"

#define Nil nullptr

struct infotypeBST {
  double jarakDariGudang;
  addressTransaksi transaksi;
};

typedef struct NodeBST *addressBST;
typedef addressBST BinTree;

struct NodeBST {
  infotypeBST info;
  addressBST left;
  addressBST right;
};

/*
   I.S. sembarang
   F.S. Terbentuk BST kosong dengan root = Nil
*/
void createTree(BinTree &root);

/*
   I.S. root terdefinisi
   F.S. Mengembalikan true jika tree kosong (root == Nil), false jika tidak
*/
bool isEmpty(BinTree root);

/*
   I.S. jarak dan transaksi terdefinisi
   F.S. Mengembalikan addressBST hasil alokasi node baru dengan left = Nil, right = Nil
*/
addressBST alokasiBST(double jarak, addressTransaksi transaksi);

/*
   I.S. P terdefinisi
   F.S. Memori node BST yang ditunjuk P didealokasi dan P = Nil
*/
void dealokasiBST(addressBST &P);

/*
   I.S. root terdefinisi (mungkin Nil), node P terdefinisi
   F.S. Node P disisipkan ke BST berdasarkan jarakDariGudang (tie-breaker: id transaksi)
*/
void insertBST(BinTree &root, addressBST P);

/*
   I.S. root, listJP, warehouseLat, dan warehouseLon terdefinisi
   F.S. BST lama dibersihkan lalu dibangun ulang dari seluruh transaksi pada MLL
*/
void BangunBSTDariMLL(BinTree &root, ListJenisPengiriman listJP,
                      double warehouseLat, double warehouseLon);

/*
   I.S. root, listJP, dan listKurir terdefinisi
   F.S. Menampilkan seluruh transaksi secara In-Order (jarak terdekat ke terjauh)
*/
void inOrder(BinTree root, ListJenisPengiriman listJP, ListKurir listKurir);

/*
   I.S. root, listJP, dan listKurir terdefinisi
   F.S. Menampilkan seluruh transaksi secara Pre-Order (root, left, right)
*/
void preOrder(BinTree root, ListJenisPengiriman listJP, ListKurir listKurir);

/*
   I.S. root, listJP, dan listKurir terdefinisi
   F.S. Menampilkan seluruh transaksi secara Post-Order (left, right, root)
*/
void postOrder(BinTree root, ListJenisPengiriman listJP, ListKurir listKurir);

/*
   I.S. root, listJP, dan listKurir terdefinisi
   F.S. Menampilkan seluruh transaksi secara Reverse In-Order (jarak terjauh ke terdekat)
*/
void reverseInOrder(BinTree root, ListJenisPengiriman listJP,
                    ListKurir listKurir);

/*
   I.S. root, listJP, listKurir, dan maxRadiusKm terdefinisi
   F.S. Menampilkan transaksi dengan jarakDariGudang <= maxRadiusKm menggunakan pruning BST
*/
int filterRadius(BinTree root, ListJenisPengiriman listJP, ListKurir listKurir,
                 double maxRadiusKm);

/*
   I.S. root terdefinisi
   F.S. Mengembalikan addressBST dengan jarak terdekat (leftmost node), atau Nil jika kosong
*/
addressBST findMin(BinTree root);

/*
   I.S. root terdefinisi
   F.S. Mengembalikan addressBST dengan jarak terjauh (rightmost node), atau Nil jika kosong
*/
addressBST findMax(BinTree root);

/*
   I.S. root, jarak, dan transaksiId terdefinisi
   F.S. Jika node ditemukan, dihapus dari BST (0, 1, atau 2 anak) dan mengembalikan true
*/
bool deleteBST(BinTree &root, double jarak, int transaksiId);

/*
   I.S. root terdefinisi
   F.S. Seluruh node BST didealokasi (tanpa menghapus node Transaksi MLL), root = Nil
*/
void clearTree(BinTree &root);

#endif
