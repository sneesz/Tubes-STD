#ifndef BST_H
#define BST_H

#include <iostream>
#include <string>
#include "Buku.h"
using namespace std;

struct InfoKatalog {
    string kode;
    adrBuku buku;
};

typedef struct NodeBST *Address;
struct NodeBST {
    InfoKatalog info;
    Address left;
    Address right;
};

typedef Address BinTree;

void createBST(BinTree &root);
Address createNode(InfoKatalog data);
void insertBST(InfoKatalog data, BinTree &node);
Address findNode(string kode, BinTree node);
void deleteNode(string kode, BinTree &node);
void inOrder(BinTree root);
void hapusPohon(BinTree &root);

#endif
