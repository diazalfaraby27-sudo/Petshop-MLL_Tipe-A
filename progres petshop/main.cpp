
#include <iostream>
#include <string>
#include <limits>
using namespace std;

// ===============================
// STRUKTUR DATA
// ===============================

struct Child {
    int id;
    string nama;
    string jenis;
    string ras;
    int umur;
    double berat;
    Child* next;
};

struct Relasi {
    int idRelasi;
    string tanggal;
    string status;
    string catatan;
    Child* tujuan;
    Relasi* next;
};

struct Parent {
    int id;
    string namaLayanan;
    double biaya;
    int durasi;
    Relasi* firstRelasi;
    Parent* next;
};

Parent* headParent = NULL;
Child* headChild = NULL;

// ===============================
// FUNGSI BANTUAN
// ===============================

void clearLine() {
    cin.ignore(numeric_limits<streamsize>::max(), '\n');
}

Parent* findParent(int id) {
    Parent* p = headParent;

    while (p != NULL) {
        if (p->id == id) {
            return p;
        }
        p = p->next;
    }

    return NULL;
}

Child* findChild(int id) {
    Child* c = headChild;

    while (c != NULL) {
        if (c->id == id) {
            return c;
        }
        c = c->next;
    }

    return NULL;
}

Relasi* findRelation(int id, Parent** pemilik = NULL,
                     Relasi** sebelumnya = NULL) {
    Parent* p = headParent;

    while (p != NULL) {
        Relasi* r = p->firstRelasi;
        Relasi* prev = NULL;

        while (r != NULL) {
            if (r->idRelasi == id) {
                if (pemilik != NULL) {
                    *pemilik = p;
                }

                if (sebelumnya != NULL) {
                    *sebelumnya = prev;
                }

                return r;
            }

            prev = r;
            r = r->next;
        }

        p = p->next;
    }

    return NULL;
}

// ===============================
// A. INSERT PARENT
// ===============================

void insertParent() {
    Parent* p = new Parent;

    cout << "ID layanan: ";
    cin >> p->id;

    if (findParent(p->id) != NULL) {
        cout << "ID layanan sudah digunakan.\n";
        delete p;
        return;
    }

    clearLine();

    cout << "Nama layanan: ";
    getline(cin, p->namaLayanan);

    cout << "Biaya: ";
    cin >> p->biaya;

    cout << "Durasi (menit): ";
    cin >> p->durasi;

    p->firstRelasi = NULL;
    p->next = NULL;

    if (headParent == NULL) {
        headParent = p;
    } else {
        Parent* t = headParent;

        while (t->next != NULL) {
            t = t->next;
        }

        t->next = p;
    }

    cout << "Parent berhasil ditambahkan.\n";
}

// ===============================
// B. INSERT CHILD
// ===============================

void insertChild() {
    Child* c = new Child;

    cout << "ID hewan: ";
    cin >> c->id;

    if (findChild(c->id) != NULL) {
        cout << "ID hewan sudah digunakan.\n";
        delete c;
        return;
    }

    clearLine();

    cout << "Nama hewan: ";
    getline(cin, c->nama);

    cout << "Jenis hewan: ";
    getline(cin, c->jenis);

    cout << "Ras: ";
    getline(cin, c->ras);

    cout << "Umur (tahun): ";
    cin >> c->umur;

    cout << "Berat (kg): ";
    cin >> c->berat;

    c->next = NULL;

    if (headChild == NULL) {
        headChild = c;
    } else {
        Child* t = headChild;

        while (t->next != NULL) {
            t = t->next;
        }

        t->next = c;
    }

    cout << "Child berhasil ditambahkan.\n";
}

// ===============================
// C. INSERT RELATION
// ===============================

void insertRelation() {
    int idP, idC;

    cout << "ID layanan: ";
    cin >> idP;

    cout << "ID hewan: ";
    cin >> idC;

    Parent* p = findParent(idP);
    Child* c = findChild(idC);

    if (p == NULL || c == NULL) {
        cout << "Parent atau Child tidak ditemukan.\n";
        return;
    }

    Relasi* cek = p->firstRelasi;

    while (cek != NULL) {
        if (cek->tujuan == c) {
            cout << "Relasi sudah tersedia.\n";
            return;
        }

        cek = cek->next;
    }

    Relasi* r = new Relasi;

    cout << "ID relasi: ";
    cin >> r->idRelasi;

    if (findRelation(r->idRelasi) != NULL) {
        cout << "ID relasi sudah digunakan.\n";
        delete r;
        return;
    }

    clearLine();

    cout << "Tanggal: ";
    getline(cin, r->tanggal);

    cout << "Status: ";
    getline(cin, r->status);

    cout << "Catatan: ";
    getline(cin, r->catatan);

    r->tujuan = c;
    r->next = NULL;

    if (p->firstRelasi == NULL) {
        p->firstRelasi = r;
    } else {
        Relasi* t = p->firstRelasi;

        while (t->next != NULL) {
            t = t->next;
        }

        t->next = r;
    }

    cout << "Relasi berhasil ditambahkan.\n";
}

// ===============================
// D. DELETE PARENT
// ===============================

void deleteParent() {
    int id;

    cout << "ID layanan yang dihapus: ";
    cin >> id;

    Parent* p = headParent;
    Parent* prev = NULL;

    while (p != NULL && p->id != id) {
        prev = p;
        p = p->next;
    }

    if (p == NULL) {
        cout << "Parent tidak ditemukan.\n";
        return;
    }

    Relasi* r = p->firstRelasi;

    while (r != NULL) {
        Relasi* hapus = r;
        r = r->next;
        delete hapus;
    }

    if (prev == NULL) {
        headParent = p->next;
    } else {
        prev->next = p->next;
    }

    delete p;

    cout << "Parent dan relasinya berhasil dihapus.\n";
}

// ===============================
// E. DELETE CHILD
// ===============================

void deleteChild() {
    int id;

    cout << "ID hewan yang dihapus: ";
    cin >> id;

    Child* c = findChild(id);

    if (c == NULL) {
        cout << "Child tidak ditemukan.\n";
        return;
    }

    Parent* p = headParent;

    while (p != NULL) {
        Relasi* r = p->firstRelasi;
        Relasi* prev = NULL;

        while (r != NULL) {
            if (r->tujuan == c) {
                Relasi* hapus = r;

                if (prev == NULL) {
                    p->firstRelasi = r->next;
                } else {
                    prev->next = r->next;
                }

                r = r->next;
                delete hapus;
            } else {
                prev = r;
                r = r->next;
            }
        }

        p = p->next;
    }

    Child* t = headChild;
    Child* prev = NULL;

    while (t != NULL && t != c) {
        prev = t;
        t = t->next;
    }

    if (prev == NULL) {
        headChild = t->next;
    } else {
        prev->next = t->next;
    }

    delete t;

    cout << "Child dan semua relasinya berhasil dihapus.\n";
}

// ===============================
// F. DELETE RELATION
// ===============================

void deleteRelation() {
    int id;

    cout << "ID relasi yang dihapus: ";
    cin >> id;

    Parent* p = NULL;
    Relasi* prev = NULL;

    Relasi* r = findRelation(id, &p, &prev);

    if (r == NULL) {
        cout << "Relasi tidak ditemukan.\n";
        return;
    }

    if (prev == NULL) {
        p->firstRelasi = r->next;
    } else {
        prev->next = r->next;
    }

    delete r;

    cout << "Relasi berhasil dihapus.\n";
}

// ===============================
// G. FIND PARENT
// ===============================

void menuFindParent() {
    int id;

    cout << "ID layanan yang dicari: ";
    cin >> id;

    Parent* p = findParent(id);

    if (p == NULL) {
        cout << "Parent tidak ditemukan.\n";
    } else {
        cout << "\nData Parent ditemukan\n";
        cout << "ID: " << p->id << endl;
        cout << "Nama layanan: " << p->namaLayanan << endl;
        cout << "Biaya: " << p->biaya << endl;
        cout << "Durasi: " << p->durasi << " menit\n";
    }
}

// ===============================
// H. FIND CHILD
// ===============================

void menuFindChild() {
    int id;

    cout << "ID hewan yang dicari: ";
    cin >> id;

    Child* c = findChild(id);

    if (c == NULL) {
        cout << "Child tidak ditemukan.\n";
    } else {
        cout << "\nData Child ditemukan\n";
        cout << "ID: " << c->id << endl;
        cout << "Nama: " << c->nama << endl;
        cout << "Jenis: " << c->jenis << endl;
        cout << "Ras: " << c->ras << endl;
        cout << "Umur: " << c->umur << " tahun\n";
        cout << "Berat: " << c->berat << " kg\n";
    }
}

// ===============================
// MEMBERSIHKAN MEMORI
// ===============================

void bersihkanMemori() {
    while (headParent != NULL) {
        Parent* p = headParent;
        headParent = headParent->next;

        Relasi* r = p->firstRelasi;

        while (r != NULL) {
            Relasi* hapus = r;
            r = r->next;
            delete hapus;
        }

        delete p;
    }

    while (headChild != NULL) {
        Child* c = headChild;
        headChild = headChild->next;
        delete c;
    }
}

// ===============================
// MAIN PROGRAM
// ===============================

int main() {
    int pilihan;

    do {
        cout << "\n===== PET SHOP MLL TIPE A =====\n";
        cout << "1. Insert Parent\n";
        cout << "2. Insert Child\n";
        cout << "3. Insert Relation\n";
        cout << "4. Delete Parent\n";
        cout << "5. Delete Child\n";
        cout << "6. Delete Relation\n";
        cout << "7. Find Parent\n";
        cout << "8. Find Child\n";
        cout << "0. Keluar\n";
        cout << "Pilih menu: ";

        if (!(cin >> pilihan)) {
            if (cin.eof()) {
                break;
            }

            cin.clear();
            clearLine();
            cout << "Input harus berupa angka!\n";
            continue;
        }

        switch (pilihan) {
            case 1:
                insertParent();
                break;

            case 2:
                insertChild();
                break;

            case 3:
                insertRelation();
                break;

            case 4:
                deleteParent();
                break;

            case 5:
                deleteChild();
                break;

            case 6:
                deleteRelation();
                break;

            case 7:
                menuFindParent();
                break;

            case 8:
                menuFindChild();
                break;

            case 0:
                cout << "Program selesai.\n";
                break;

            default:
                cout << "Pilihan tidak valid!\n";
        }

    } while (pilihan != 0);

    bersihkanMemori();

    return 0;
}
