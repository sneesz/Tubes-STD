#include "BST.h"

void createBST(BinTree &root) {
    root = nullptr;
}

Address createNode(InfoKatalog data) {
    Address baru = new NodeBST;
    baru->info = data;
    baru->left = nullptr;
    baru->right = nullptr;
    return baru;
}

void insertBST(InfoKatalog data, BinTree &node) {
    if (node == nullptr) {
        node = createNode(data);
    } else {
        if (node->info.kode > data.kode) {
            insertBST(data, node->left);
        } else if (node->info.kode < data.kode) {
            insertBST(data, node->right);
        } else {
            cout << "Kode buku duplikat di katalog." << endl;
        }
    }
}

Address findNode(string kode, BinTree node) {
    Address ketemu = node;
    if (node != nullptr) {
        if (node->info.kode > kode) {
            ketemu = findNode(kode, node->left);
        } else if (node->info.kode < kode) {
            ketemu = findNode(kode, node->right);
        }
    }
    return ketemu;
}

void deleteNode(string kode, BinTree &node) {
    if (node != nullptr) {
        if (node->info.kode > kode) {
            deleteNode(kode, node->left);
        } else if (node->info.kode < kode) {
            deleteNode(kode, node->right);
        } else {
            Address hapus = node;
            if (node->left == nullptr) {
                node = node->right;
                delete hapus;
            } else if (node->right == nullptr) {
                node = node->left;
                delete hapus;
            } else {
                Address pengganti = node->right;
                while (pengganti->left != nullptr) {
                    pengganti = pengganti->left;
                }
                node->info = pengganti->info;
                deleteNode(pengganti->info.kode, node->right);
            }
        }
    }
}

void inOrder(BinTree root) {
    if (root != nullptr) {
        inOrder(root->left);
        cout << root->info.buku->info.kode << " | " << root->info.buku->info.judul << " | "
             << root->info.buku->info.penulis << " | tersedia " << root->info.buku->info.tersedia
             << "/" << root->info.buku->info.jumlah << endl;
        inOrder(root->right);
    }
}

void hapusPohon(BinTree &root) {
    if (root != nullptr) {
        hapusPohon(root->left);
        hapusPohon(root->right);
        delete root;
        root = nullptr;
    }
}
