#ifndef BST_JARAK_H
#define BST_JARAK_H

#include "jenis_pengiriman.h"
#include "kurir.h"
#include "transaksi.h"

struct BSTJarakNode {
  double jarakDariGudang;
  Transaksi *transaksi;
  BSTJarakNode *left;
  BSTJarakNode *right;
};

/* 
   I.S. sembarang
   F.S. Terbentuk BST kosong dengan root = nullptr
*/
void InitBST(BSTJarakNode *&root);

/* 
   I.S. root terdefinisi (mungkin nullptr), jarak dan pointer transaksi terdefinisi
   F.S. Node baru disisipkan ke BST berdasarkan jarakDariGudang (tie-breaker: id transaksi)
*/
void InsertBST(BSTJarakNode *&root, double jarak, Transaksi *transaksi);

/* 
   I.S. root, listJP, warehouseLat, dan warehouseLon terdefinisi
   F.S. BST lama dibersihkan lalu dibangun ulang dari seluruh transaksi pada MLL
        dengan jarak dihitung menggunakan fungsi Haversine dari titik gudang
*/
void BangunBSTDariMLL(BSTJarakNode *&root, ListJenisPengiriman listJP,
                      double warehouseLat, double warehouseLon);

/* 
   I.S. root, listJP, dan listKurir terdefinisi
   F.S. Menampilkan seluruh transaksi terurut dari jarak terdekat ke terjauh (In-Order Traversal)
*/
void TampilInOrderBST(BSTJarakNode *root, ListJenisPengiriman listJP,
                      ListKurir listKurir);

/* 
   I.S. root, listJP, dan listKurir terdefinisi
   F.S. Menampilkan seluruh transaksi terurut dari jarak terjauh ke terdekat (Reverse In-Order)
*/
void TampilReverseInOrderBST(BSTJarakNode *root, ListJenisPengiriman listJP,
                             ListKurir listKurir);

/* 
   I.S. root, listJP, listKurir, dan maxRadiusKm terdefinisi
   F.S. Menampilkan transaksi dengan jarakDariGudang <= maxRadiusKm menggunakan pruning BST
        dan mengembalikan jumlah transaksi yang memenuhi filter
*/
int TampilFilterRadiusBST(BSTJarakNode *root, ListJenisPengiriman listJP,
                          ListKurir listKurir, double maxRadiusKm);

/* 
   I.S. root terdefinisi
   F.S. Mengembalikan pointer ke node dengan jarak terdekat (leftmost node), atau nullptr jika kosong
*/
BSTJarakNode *FindMinBST(BSTJarakNode *root);

/* 
   I.S. root terdefinisi
   F.S. Mengembalikan pointer ke node dengan jarak terjauh (rightmost node), atau nullptr jika kosong
*/
BSTJarakNode *FindMaxBST(BSTJarakNode *root);

/* 
   I.S. root, jarak, dan transaksiId terdefinisi
   F.S. Jika node ditemukan, dihapus dari BST (menangani 0, 1, dan 2 anak) dan mengembalikan true
*/
bool HapusNodeBST(BSTJarakNode *&root, double jarak, int transaksiId);

/* 
   I.S. root terdefinisi
   F.S. Seluruh node BST didealokasi (tanpa menghapus node Transaksi MLL), root = nullptr
*/
void ClearBST(BSTJarakNode *&root);

#endif
