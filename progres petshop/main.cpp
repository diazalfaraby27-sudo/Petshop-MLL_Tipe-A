
#include <iostream>
#include <string>
#include <limits>
using namespace std;

// =====================================
// STRUKTUR DATA
// =====================================

// CHILD - SINGLE LINKED LIST
struct Child {
    int id;
    string nama;
    string jenis;
    string ras;
    int umur;
    double berat;
    Child* next;
};

// RELASI - SINGLE LINKED LIST
struct Relasi {
    int idRelasi;
    string tanggal;
    string status;
    Child* tujuan;
    Relasi* next;
};

// PARENT - DOUBLE LINKED LIST
struct Parent {
    int id;
    string namaLayanan;
    double biaya;
    int durasi;
    Relasi* firstRelasi;
    Parent* next;
    Parent* prev;
};

Parent* headParent = NULL;
Child* headChild = NULL;

// =====================================
// FUNGSI FIND PARENT
// =====================================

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

// =====================================
// FUNGSI FIND CHILD
// =====================================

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

// =====================================
// 1. INSERT PARENT (DLL)
// =====================================

void insertParent() {
    Parent* p = new Parent;

    cout << "ID Layanan: ";
    cin >> p->id;

    if (findParent(p->id) != NULL) {
        cout << "ID Parent sudah digunakan!\n";
        delete p;
        return;
    }

    cin.ignore(numeric_limits<streamsize>::max(), '\n');

    cout << "Nama Layanan: ";
    getline(cin, p->namaLayanan);

    cout << "Biaya: ";
    cin >> p->biaya;

    cout << "Durasi (menit): ";
    cin >> p->durasi;

    p->firstRelasi = NULL;
    p->next = NULL;
    p->prev = NULL;

    if (headParent == NULL) {
        headParent = p;
    } else {
        Parent* bantu = headParent;

        while (bantu->next != NULL) {
            bantu = bantu->next;
        }

        bantu->next = p;
        p->prev = bantu;
    }

    cout << "Parent berhasil ditambahkan!\n";
}

// =====================================
// 2. INSERT CHILD (SLL)
// =====================================

void insertChild() {
    Child* c = new Child;

    cout << "ID Hewan: ";
    cin >> c->id;

    if (findChild(c->id) != NULL) {
        cout << "ID Child sudah digunakan!\n";
        delete c;
        return;
    }

    cin.ignore(numeric_limits<streamsize>::max(), '\n');

    cout << "Nama Hewan: ";
    getline(cin, c->nama);

    cout << "Jenis Hewan: ";
    getline(cin, c->jenis);

    cout << "Ras: ";
    getline(cin, c->ras);

    cout << "Umur: ";
    cin >> c->umur;

    cout << "Berat (kg): ";
    cin >> c->berat;

    c->next = NULL;

    if (headChild == NULL) {
        headChild = c;
    } else {
        Child* bantu = headChild;

        while (bantu->next != NULL) {
            bantu = bantu->next;
        }

        bantu->next = c;
    }

    cout << "Child berhasil ditambahkan!\n";
}

// =====================================
// 3. INSERT RELATION
// =====================================

void insertRelation() {
    int idP, idC;

    cout << "ID Layanan: ";
    cin >> idP;

    cout << "ID Hewan: ";
    cin >> idC;

    Parent* p = findParent(idP);
    Child* c = findChild(idC);

    if (p == NULL || c == NULL) {
        cout << "Parent atau Child tidak ditemukan!\n";
        return;
    }

    Relasi* bantu = p->firstRelasi;

    while (bantu != NULL) {
        if (bantu->tujuan == c) {
            cout << "Relasi sudah tersedia!\n";
            return;
        }
        bantu = bantu->next;
    }

    Relasi* r = new Relasi;

    cout << "ID Relasi: ";
    cin >> r->idRelasi;

    cout << "Tanggal: ";
    cin >> r->tanggal;

    cout << "Status: ";
    cin.ignore(numeric_limits<streamsize>::max(), '\n');
    getline(cin, r->status);

    r->tujuan = c;
    r->next = NULL;

    if (p->firstRelasi == NULL) {
        p->firstRelasi = r;
    } else {
        bantu = p->firstRelasi;

        while (bantu->next != NULL) {
            bantu = bantu->next;
        }

        bantu->next = r;
    }

    cout << "Relasi berhasil ditambahkan!\n";
}

// =====================================
// 4. FIND PARENT
// =====================================

void menuFindParent() {
    int id;

    cout << "Masukkan ID Layanan: ";
    cin >> id;

    Parent* p = findParent(id);

    if (p == NULL) {
        cout << "Parent tidak ditemukan!\n";
    } else {
        cout << "\nData Parent ditemukan\n";
        cout << "ID: " << p->id << endl;
        cout << "Nama Layanan: " << p->namaLayanan << endl;
        cout << "Biaya: " << p->biaya << endl;
        cout << "Durasi: " << p->durasi << " menit\n";
    }
}

// =====================================
// 5. SHOW ALL PARENT
// =====================================

void showParent() {
    if (headParent == NULL) {
        cout << "List Parent masih kosong!\n";
        return;
    }

    Parent* p = headParent;

    cout << "\n===== DATA LAYANAN PET SHOP =====\n";

    while (p != NULL) {
        cout << "ID: " << p->id << endl;
        cout << "Nama Layanan: " << p->namaLayanan << endl;
        cout << "Biaya: " << p->biaya << endl;
        cout << "Durasi: " << p->durasi << " menit\n";
        cout << "--------------------------\n";

        p = p->next;
    }
}

// =====================================
// 6. SHOW ALL CHILD
// =====================================

void showChild() {
    if (headChild == NULL) {
        cout << "List Child masih kosong!\n";
        return;
    }

    Child* c = headChild;

    cout << "\n===== DATA HEWAN PET SHOP =====\n";

    while (c != NULL) {
        cout << "ID: " << c->id << endl;
        cout << "Nama: " << c->nama << endl;
        cout << "Jenis: " << c->jenis << endl;
        cout << "Ras: " << c->ras << endl;
        cout << "Umur: " << c->umur << " tahun\n";
        cout << "Berat: " << c->berat << " kg\n";
        cout << "--------------------------\n";

        c = c->next;
    }
}

// =====================================
// 7. SHOW CHILD DARI PARENT
// =====================================

void showChildFromParent() {
    int id;

    cout << "Masukkan ID Layanan: ";
    cin >> id;

    Parent* p = findParent(id);

    if (p == NULL) {
        cout << "Parent tidak ditemukan!\n";
        return;
    }

    cout << "\nHewan pada layanan "
         << p->namaLayanan << ":\n";

    Relasi* r = p->firstRelasi;

    if (r == NULL) {
        cout << "Belum ada hewan yang terhubung.\n";
        return;
    }

    while (r != NULL) {
        cout << "- " << r->tujuan->nama << endl;
        r = r->next;
    }
}

// =====================================
// 8. COUNT RELATION SETIAP PARENT
// =====================================

void countRelationParent() {
    if (headParent == NULL) {
        cout << "List Parent masih kosong!\n";
        return;
    }

    Parent* p = headParent;

    cout << "\n===== JUMLAH RELASI SETIAP LAYANAN =====\n";

    while (p != NULL) {
        int jumlah = 0;
        Relasi* r = p->firstRelasi;

        while (r != NULL) {
            jumlah++;
            r = r->next;
        }

        cout << p->namaLayanan
             << " memiliki "
             << jumlah << " relasi.\n";

        p = p->next;
    }
}

// =====================================
// MAIN PROGRAM
// =====================================

int main() {
    int pilihan;

    do {
        cout << "\n===== PET SHOP MLL TIPE A =====\n";
        cout << "1. Insert Parent\n";
        cout << "2. Insert Child\n";
        cout << "3. Insert Relation\n";
        cout << "4. Find Parent\n";
        cout << "5. Show All Parent\n";
        cout << "6. Show All Child\n";
        cout << "7. Show Child dari Parent\n";
        cout << "8. Count Relation setiap Parent\n";
        cout << "0. Keluar\n";
        cout << "Pilih Menu: ";

        if (!(cin >> pilihan)) {
            if (cin.eof()) break;
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            cout << "Masukkan angka yang benar!\n";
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
                menuFindParent();
                break;
            case 5:
                showParent();
                break;
            case 6:
                showChild();
                break;
            case 7:
                showChildFromParent();
                break;
            case 8:
                countRelationParent();
                break;
            case 0:
                cout << "Program selesai.\n";
                break;
            default:
                cout << "Pilihan tidak tersedia!\n";
        }

    } while (pilihan != 0);

    return 0;
}
