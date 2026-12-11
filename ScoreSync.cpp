// ScoreSync - 8 FItur
// Fitur 1: Tambah Peserta
// Fitur 2: Tampilkan Data
// Fitur 3: Ubah Data
// Fitur 4: Hapus Data
// Fitur 5: Cari Peserta
// Fitur 6: Hitung Rata-rata
// Fitur 7: Ranking
// Fitur 8: Statistik Nilai

#include <iostream>
#include <iomanip>
#include <string>
#include <cmath>
#include <cctype>
#include <cstdlib>
using namespace std;

const int JUMLAH_JURI     = 3;
const int JUMLAH_KRITERIA = 3;

struct Juri {
    string idJuri;        
    string namaJuri;
};

// bobot kriteria: 40%, 30%, 30%
struct Kriteria {
    string idKriteria;    
    string namaKriteria;
    double bobot;
};

// MLL: node child (skor juri)
struct NodeSkor {         
    string idJuri;
    string idKriteria;
    int skorJuri;         // input skor dari 0 - 100
    NodeSkor* next;
};

// MLL: node parent (peserta)
struct NodePeserta {      
    string idPeserta;     
    string namaPeserta;
    double nilaiAkhir;    
    NodeSkor* child;
    NodePeserta* next;
};

// BST (mengurutkan NilaiAkhir)
struct NodeBST {          
    NodePeserta* peserta; 
    NodeBST* left;
    NodeBST* right;
};

// membuat format id jadi lebih rapi
string formatId(const string& prefix, int n) {
    string s = to_string(n);
    while (s.size() < 3) s = "0" + s;
    return prefix + "-" + s;
}

// ketika angka yang diinput bukan di rentang 0-100, maka akan terus mengulang pertanyaan hingga angka yang diinput valid
int bacaAngka(const string& pesan, int minV, int maxV) {
    int x = minV;
    bool valid = false;
    while (!valid) {
        cout << pesan;
        if (cin >> x) {
            cin.ignore(10000, '\n');
            if (x >= minV && x <= maxV) valid = true;
            else cout << "Input harus antara " << minV << " dan " << maxV << ".\n";
        } else if (cin.eof()) {
            cout << "\nInput berakhir.\n";
            x = minV;
            valid = true;
        } else {
            cin.clear();
            cin.ignore(10000, '\n');
            cout << "Input harus berupa angka.\n";
        }
    }
    return x;
}

// ketika menginput teks (misalnya nama), dan terus bertanya sampai teksnya tidak kosong
string bacaTeks(const string& pesan) {
    string hasil = "";
    bool valid = false;
    while (!valid) {
        string s;
        cout << pesan;
        if (!getline(cin, s)) {
            cout << "\nInput berakhir.\n";
            valid = true;
        } else {
            size_t a = s.find_first_not_of(" \t\r");
            if (a == string::npos) {
                cout << "Tidak boleh kosong.\n";
            } else {
                size_t b = s.find_last_not_of(" \t\r");
                hasil = s.substr(a, b - a + 1);
                valid = true;
            }
        }
    }
    return hasil;
}

// mengubah semua huruf menjadi huruf besar
string besar(string s) {
    for (size_t i = 0; i < s.size(); i++) s[i] = toupper((unsigned char)s[i]);
    return s;
}

// mengubah semua huruf menjadi huruf kecil (untuk pencarian nama)
string kecil(string s) {
    for (size_t i = 0; i < s.size(); i++) s[i] = tolower((unsigned char)s[i]);
    return s;
}

// jika user mengetik angka saja (misalnya 1), diubah jadi PSR-001
string normalisasiId(const string& in) {
    bool angka = !in.empty();
    for (size_t i = 0; i < in.size(); i++) {
        if (!isdigit((unsigned char)in[i])) angka = false;
    }
    string hasil;
    if (angka) hasil = formatId("PSR", atoi(in.c_str()));
    else hasil = besar(in);
    return hasil;
}

// membaca angka desimal (misalnya nilai akhir yang dicari), terus bertanya sampai inputnya valid
double bacaDesimal(const string& pesan) {
    double x = 0;
    bool valid = false;
    while (!valid) {
        cout << pesan;
        if (cin >> x) {
            cin.ignore(10000, '\n');
            valid = true;
        } else if (cin.eof()) {
            cout << "\nInput berakhir.\n";
            x = 0;
            valid = true;
        } else {
            cin.clear();
            cin.ignore(10000, '\n');
            cout << "Input harus berupa angka.\n";
        }
    }
    return x;
}

void tampilMenu() {
    cout << "\nMENU UTAMA SCORESYNC: \n";
    cout << "1. Tambah Peserta\n";
    cout << "2. Tampilkan Data\n";
    cout << "3. Ubah Data\n";
    cout << "4. Hapus Data\n";
    cout << "5. Cari Peserta\n";
    cout << "6. Hitung Rata-rata\n";
    cout << "7. Ranking\n";
    cout << "8. Statistik Nilai\n";
    cout << "0. Keluar\n";
}

void inisialisasiKriteria(Kriteria daftarKriteria[]) {
    const string nama[JUMLAH_KRITERIA]  = {"Kriteria 1", "Kriteria 2", "Kriteria 3"};
    const double bobot[JUMLAH_KRITERIA] = {0.4, 0.3, 0.3};
    for (int k = 0; k < JUMLAH_KRITERIA; k++) {
        daftarKriteria[k].idKriteria   = formatId("KRT", k + 1);
        daftarKriteria[k].namaKriteria = nama[k];
        daftarKriteria[k].bobot        = bobot[k];
    }
}

void inputJuri(Juri daftarJuri[], const Kriteria daftarKriteria[]) {
    cout << "Nama Juri: \n";
    for (int j = 0; j < JUMLAH_JURI; j++) {
        daftarJuri[j].idJuri   = formatId("JRI", j + 1);
        daftarJuri[j].namaJuri = bacaTeks("Nama juri ke-" + to_string(j + 1) + ": ");
    }
    cout << "\nKriteria penilaian:\n";
    for (int k = 0; k < JUMLAH_KRITERIA; k++) {
        cout << daftarKriteria[k].idKriteria << " " << daftarKriteria[k].namaKriteria << " (bobot " << (int)(daftarKriteria[k].bobot * 100 + 0.5) << "%)\n";
    }
}

NodeSkor* cariSkor(NodePeserta* p, const string& idJuri, const string& idKriteria) {
    NodeSkor* s = p->child;
    while (s != NULL && !(s->idJuri == idJuri && s->idKriteria == idKriteria)) {
        s = s->next;
    }
    return s;
}

// Ubah skor jika sudah ada, kalau belum ada buat node baru di akhir list child
void setSkor(NodePeserta* p, const string& idJuri, const string& idKriteria, int skor) {
    NodeSkor* s = cariSkor(p, idJuri, idKriteria);
    if (s != NULL) {
        s->skorJuri = skor;
    } else {
        NodeSkor* baru = new NodeSkor;
        baru->idJuri = idJuri;
        baru->idKriteria = idKriteria;
        baru->skorJuri = skor;
        baru->next = NULL;
        if (p->child == NULL) {
            p->child = baru;
        } else {
            NodeSkor* bantu = p->child;
            while (bantu->next != NULL) bantu = bantu->next;
            bantu->next = baru;
        }
    }
}

void hapusChild(NodePeserta* p) {
    while (p->child != NULL) {
        NodeSkor* hapus = p->child;
        p->child = p->child->next;
        delete hapus;
    }
}

// Rumus: rata-rata skor tiap kriteria (antar juri) x bobot, lalu dijumlahkan
double hitungNilaiAkhir(NodePeserta* p, const Kriteria daftarKriteria[]) {
    double jumlah[JUMLAH_KRITERIA] = {0, 0, 0};
    for (NodeSkor* s = p->child; s != NULL; s = s->next) {
        for (int k = 0; k < JUMLAH_KRITERIA; k++) {
            if (s->idKriteria == daftarKriteria[k].idKriteria) jumlah[k] += s->skorJuri;
        }
    }
    double na = 0;
    for (int k = 0; k < JUMLAH_KRITERIA; k++) {
        double rataKriteria = jumlah[k] / JUMLAH_JURI;
        na += rataKriteria * daftarKriteria[k].bobot;
    }
    return round(na * 100.0) / 100.0;   // dibulatkan 2 desimal
}

void tambahKeMLL(NodePeserta*& head, NodePeserta* p) {
    if (head == NULL) {
        head = p;
    } else {
        NodePeserta* bantu = head;
        while (bantu->next != NULL) bantu = bantu->next;
        bantu->next = p;
    }
}

// mencari peserta di MLL berdasarkan id, hasilnya NULL kalau tidak ketemu
NodePeserta* cariPesertaById(NodePeserta* head, const string& id) {
    NodePeserta* p = head;
    while (p != NULL && p->idPeserta != id) {
        p = p->next;
    }
    return p;
}

// menghapus peserta dari MLL, beserta semua node skornya
void hapusDariMLL(NodePeserta*& head, NodePeserta* p) {
    if (head == p) {
        head = p->next;
    } else {
        NodePeserta* bantu = head;
        while (bantu != NULL && bantu->next != p) bantu = bantu->next;
        if (bantu != NULL) bantu->next = p->next;
    }
    hapusChild(p);
    delete p;
}

int hitungJumlahPeserta(NodePeserta* head) {
    int n = 0;
    for (NodePeserta* p = head; p != NULL; p = p->next) n++;
    return n;
}

void tampilDetailPeserta(NodePeserta* p, const Juri daftarJuri[], const Kriteria daftarKriteria[]) {
    cout << p->idPeserta << " | " << p->namaPeserta
         << " | NA: " << fixed << setprecision(2) << p->nilaiAkhir << "\n";
    for (int j = 0; j < JUMLAH_JURI; j++) {
        cout << "   Juri " << (j + 1) << " (" << daftarJuri[j].namaJuri << "):";
        for (int k = 0; k < JUMLAH_KRITERIA; k++) {
            NodeSkor* s = cariSkor(p, daftarJuri[j].idJuri, daftarKriteria[k].idKriteria);
            cout << "  K" << (k + 1) << "=";
            if (s != NULL) cout << s->skorJuri;
            else cout << "-";
        }
        cout << "\n";
    }
}

// NA lebih kecil ke kiri. Jika NA sama, idPeserta yang lebih kecil ke kiri.
bool lebihKecil(NodePeserta* a, NodePeserta* b) {
    bool hasil;
    if (a->nilaiAkhir != b->nilaiAkhir) hasil = a->nilaiAkhir < b->nilaiAkhir;
    else hasil = a->idPeserta < b->idPeserta;
    return hasil;
}

NodeBST* insertBST(NodeBST* node, NodePeserta* p) {
    if (node == NULL) {
        node = new NodeBST;
        node->peserta = p;
        node->left = NULL;
        node->right = NULL;
    } else if (lebihKecil(p, node->peserta)) {
        node->left = insertBST(node->left, p);
    } else {
        node->right = insertBST(node->right, p);
    }
    return node;
}

// mencari node paling kiri di BST (nilai akhir paling kecil)
NodeBST* nodeTerkecil(NodeBST* n) {
    while (n->left != NULL) n = n->left;
    return n;
}

// hapus dari BST harus dilakukan SEBELUM nilaiAkhir diubah atau node MLL dihapus,
// karena posisi node di BST ditentukan oleh nilaiAkhir yang lama
NodeBST* hapusBST(NodeBST* node, NodePeserta* p) {
    if (node != NULL) {
        if (node->peserta == p) {
            if (node->left == NULL) {                    // tanpa anak kiri (atau tanpa anak)
                NodeBST* kanan = node->right;
                delete node;
                node = kanan;
            } else if (node->right == NULL) {            // hanya anak kiri
                NodeBST* kiri = node->left;
                delete node;
                node = kiri;
            } else {                                     // dua anak: pakai suksesor
                NodeBST* suksesor = nodeTerkecil(node->right);
                node->peserta = suksesor->peserta;
                node->right = hapusBST(node->right, suksesor->peserta);
            }
        } else if (lebihKecil(p, node->peserta)) {
            node->left = hapusBST(node->left, p);
        } else {
            node->right = hapusBST(node->right, p);
        }
    }
    return node;
}

void hapusSemuaBST(NodeBST* n) {
    if (n != NULL) {
        hapusSemuaBST(n->left);
        hapusSemuaBST(n->right);
        delete n;
    }
}

void bebaskanMemori(NodePeserta*& head, NodeBST*& root) {
    hapusSemuaBST(root);
    root = NULL;
    while (head != NULL) {
        NodePeserta* p = head;
        head = head->next;
        hapusChild(p);
        delete p;
    }
}

void tambahPeserta(NodePeserta*& head, NodeBST*& root, int& counterPeserta,
                   const Juri daftarJuri[], const Kriteria daftarKriteria[]) {
    int n = bacaAngka("Jumlah peserta yang ingin ditambahkan (1-100): ", 1, 100);
    for (int i = 1; i <= n; i++) {
        cout << "\nPeserta ke-" << i << " dari " << n << "\n";
        string nama = bacaTeks("Nama peserta: ");

        NodePeserta* p = new NodePeserta;
        counterPeserta++;
        p->idPeserta = formatId("PSR", counterPeserta);
        p->namaPeserta = nama;
        p->nilaiAkhir = 0;
        p->child = NULL;
        p->next = NULL;

        cout << "ID peserta: " << p->idPeserta << "\n";
        for (int j = 0; j < JUMLAH_JURI; j++) {
            if (j > 0) cout << "\n";
            for (int k = 0; k < JUMLAH_KRITERIA; k++) {
                int skor = bacaAngka("Skor " + daftarJuri[j].namaJuri + " untuk " + daftarKriteria[k].namaKriteria + " (0-100): ", 0, 100);
                setSkor(p, daftarJuri[j].idJuri, daftarKriteria[k].idKriteria, skor);
            }
        }

        p->nilaiAkhir = hitungNilaiAkhir(p, daftarKriteria);   // utk hitung nilai akhir
        tambahKeMLL(head, p);                                  // simpan ke MLL
        root = insertBST(root, p);                             // masukkan ke BST

        cout << "Peserta " << p->namaPeserta << " ditambahkan. NA = "
             << fixed << setprecision(2) << p->nilaiAkhir << "\n";
    }
}

void tampilkanData(NodePeserta* head, const Juri daftarJuri[], const Kriteria daftarKriteria[]) {
    if (head == NULL) {
        cout << "Belum ada data peserta.\n";
    } else {
        cout << "\nData Peserta: \n";
        for (NodePeserta* p = head; p != NULL; p = p->next) {
            tampilDetailPeserta(p, daftarJuri, daftarKriteria);
            cout << "\n";
        }
        cout << "Total peserta: " << hitungJumlahPeserta(head) << "\n";
    }
}

// ubah nama atau skor peserta. kalau skor berubah, NA dihitung ulang
// dan node peserta dihapus lalu dimasukkan lagi ke BST
void ubahData(NodePeserta* head, NodeBST*& root,
              const Juri daftarJuri[], const Kriteria daftarKriteria[]) {
    if (head == NULL) {
        cout << "Belum ada data peserta.\n";
    } else {
        string id = normalisasiId(bacaTeks("ID peserta yang diubah (contoh PSR-001 atau 1): "));
        NodePeserta* p = cariPesertaById(head, id);
        if (p == NULL) {
            cout << "Peserta dengan ID " << id << " tidak ditemukan.\n";
        } else {
            tampilDetailPeserta(p, daftarJuri, daftarKriteria);
            cout << "\n1. Ubah nama\n2. Ubah satu skor\n3. Ubah semua skor\n0. Batal\n";
            int pil = bacaAngka("Pilihan: ", 0, 3);

            if (pil == 1) {
                p->namaPeserta = bacaTeks("Nama baru: ");
                cout << "Nama berhasil diubah.\n";
            } else if (pil == 2 || pil == 3) {
                root = hapusBST(root, p);          // hapus dari BST dulu (NA lama masih dipakai)
                if (pil == 2) {
                    int j = bacaAngka("Juri ke- (1-3): ", 1, JUMLAH_JURI) - 1;
                    int k = bacaAngka("Kriteria ke- (1-3): ", 1, JUMLAH_KRITERIA) - 1;
                    int skor = bacaAngka("Skor baru (0-100): ", 0, 100);
                    setSkor(p, daftarJuri[j].idJuri, daftarKriteria[k].idKriteria, skor);
                } else {
                    for (int j = 0; j < JUMLAH_JURI; j++) {
                        if (j > 0) cout << "\n";
                        for (int k = 0; k < JUMLAH_KRITERIA; k++) {
                            int skor = bacaAngka("Skor " + daftarJuri[j].namaJuri + " untuk " +
                                                 daftarKriteria[k].namaKriteria + " (0-100): ", 0, 100);
                            setSkor(p, daftarJuri[j].idJuri, daftarKriteria[k].idKriteria, skor);
                        }
                    }
                }
                p->nilaiAkhir = hitungNilaiAkhir(p, daftarKriteria);   // hitung ulang NA
                root = insertBST(root, p);                             // insert ulang dengan NA baru
                cout << "Skor berhasil diubah. NA baru = "
                     << fixed << setprecision(2) << p->nilaiAkhir << "\n";
            }
        }
    }
}

// hapus peserta: dari BST dulu, baru dari MLL
void hapusData(NodePeserta*& head, NodeBST*& root,
               const Juri daftarJuri[], const Kriteria daftarKriteria[]) {
    if (head == NULL) {
        cout << "Belum ada data peserta.\n";
    } else {
        string id = normalisasiId(bacaTeks("ID peserta yang dihapus (contoh PSR-001 atau 1): "));
        NodePeserta* p = cariPesertaById(head, id);
        if (p == NULL) {
            cout << "Peserta dengan ID " << id << " tidak ditemukan.\n";
        } else {
            tampilDetailPeserta(p, daftarJuri, daftarKriteria);
            int yakin = bacaAngka("Yakin menghapus? (1 = ya, 0 = tidak): ", 0, 1);
            if (yakin == 1) {
                root = hapusBST(root, p);     // BST dulu
                hapusDariMLL(head, p);        // lalu MLL (child dan parent)
                cout << "Peserta berhasil dihapus.\n";
            } else {
                cout << "Dibatalkan.\n";
            }
        }
    }
}

// mencari peserta di BST berdasarkan nilai akhir
static void cariNA(NodeBST* n, double target, int& ditemukan,
                   const Juri daftarJuri[], const Kriteria daftarKriteria[]) {
    if (n != NULL) {
        double na = n->peserta->nilaiAkhir;
        if (fabs(na - target) < 0.005) {
            tampilDetailPeserta(n->peserta, daftarJuri, daftarKriteria);
            cout << "\n";
            ditemukan++;
            cariNA(n->left, target, ditemukan, daftarJuri, daftarKriteria);   // NA sama bisa di kiri atau kanan
            cariNA(n->right, target, ditemukan, daftarJuri, daftarKriteria);
        } else if (target < na) {
            cariNA(n->left, target, ditemukan, daftarJuri, daftarKriteria);
        } else {
            cariNA(n->right, target, ditemukan, daftarJuri, daftarKriteria);
        }
    }
}

// cari peserta berdasarkan id atau nama (lewat MLL), atau nilai akhir (lewat BST)
void cariPeserta(NodePeserta* head, NodeBST* root,
                 const Juri daftarJuri[], const Kriteria daftarKriteria[]) {
    if (head == NULL) {
        cout << "Belum ada data peserta.\n";
    } else {
        cout << "1. Cari berdasarkan ID (MLL)\n2. Cari berdasarkan nama (MLL)\n"
             << "3. Cari berdasarkan nilai akhir (BST)\n0. Batal\n";
        int pil = bacaAngka("Pilihan: ", 0, 3);

        if (pil == 1) {
            string id = normalisasiId(bacaTeks("ID peserta: "));
            NodePeserta* p = cariPesertaById(head, id);
            if (p != NULL) {
                cout << "\n";
                tampilDetailPeserta(p, daftarJuri, daftarKriteria);
            } else {
                cout << "Peserta tidak ditemukan.\n";
            }
        } else if (pil == 2) {
            string kata = kecil(bacaTeks("Nama (boleh sebagian): "));
            int ditemukan = 0;
            cout << "\n";
            for (NodePeserta* p = head; p != NULL; p = p->next) {
                if (kecil(p->namaPeserta).find(kata) != string::npos) {
                    tampilDetailPeserta(p, daftarJuri, daftarKriteria);
                    cout << "\n";
                    ditemukan++;
                }
            }
            if (ditemukan == 0) cout << "Peserta tidak ditemukan.\n";
        } else if (pil == 3) {
            double target = bacaDesimal("Nilai akhir yang dicari (contoh 84.10): ");
            target = round(target * 100.0) / 100.0;
            int ditemukan = 0;
            cout << "\n";
            cariNA(root, target, ditemukan, daftarJuri, daftarKriteria);
            if (ditemukan == 0) cout << "Tidak ada peserta dengan NA tersebut.\n";
        }
    }
}

// menghitung rata-rata skor tiap kriteria dari semua peserta
void hitungRataRata(NodePeserta* head, const Kriteria daftarKriteria[]) {
    if (head == NULL) {
        cout << "Belum ada data peserta.\n";
    } else {
        double total[JUMLAH_KRITERIA] = {0, 0, 0};
        int n = 0;
        for (NodePeserta* p = head; p != NULL; p = p->next) {
            n++;
            for (NodeSkor* s = p->child; s != NULL; s = s->next) {
                for (int k = 0; k < JUMLAH_KRITERIA; k++) {
                    if (s->idKriteria == daftarKriteria[k].idKriteria) total[k] += s->skorJuri;
                }
            }
        }
        cout << "\nRata-rata Skor per Kriteria (" << n << " peserta): \n";
        for (int k = 0; k < JUMLAH_KRITERIA; k++) {
            cout << daftarKriteria[k].idKriteria << " " << daftarKriteria[k].namaKriteria << ": "
                 << fixed << setprecision(2) << total[k] / (n * JUMLAH_JURI) << "\n";
        }
    }
}

// penelusuran BST dari kanan ke root ke kiri, jadi urut dari NA tertinggi
static void telusuriRanking(NodeBST* n, int& no) {
    if (n != NULL) {
        telusuriRanking(n->right, no);
        cout << setw(3) << no << ". " << n->peserta->idPeserta << " | "
             << n->peserta->namaPeserta << " | NA: "
             << fixed << setprecision(2) << n->peserta->nilaiAkhir << "\n";
        no++;
        telusuriRanking(n->left, no);
    }
}

// menampilkan ranking peserta
void tampilRanking(NodeBST* root) {
    if (root == NULL) {
        cout << "Belum ada data peserta.\n";
    } else {
        cout << "\nRanking Peserta (NA tertinggi ke terendah): \n";
        int no = 1;
        telusuriRanking(root, no);
    }
}

// menampilkan NA tertinggi, NA terendah, dan rata-rata NA
void tampilStatistik(NodePeserta* head, NodeBST* root) {
    if (root == NULL) {
        cout << "Belum ada data peserta.\n";
    } else {
        NodeBST* tertinggi = root;
        while (tertinggi->right != NULL) tertinggi = tertinggi->right;
        NodeBST* terendah = nodeTerkecil(root);

        double total = 0;
        int n = 0;
        for (NodePeserta* p = head; p != NULL; p = p->next) {
            total += p->nilaiAkhir;
            n++;
        }
        cout << "\nStatistik Nilai Akhir: \n";
        cout << "Jumlah peserta : " << n << "\n";
        cout << "NA tertinggi   : " << fixed << setprecision(2) << tertinggi->peserta->nilaiAkhir
             << " (" << tertinggi->peserta->namaPeserta << ")\n";
        cout << "NA terendah    : " << terendah->peserta->nilaiAkhir
             << " (" << terendah->peserta->namaPeserta << ")\n";
        cout << "Rata-rata NA   : " << total / n << "\n";
    }
}

int main() {
    NodePeserta* head = NULL;
    NodeBST* root = NULL;
    int counterPeserta = 0;
    Juri daftarJuri[JUMLAH_JURI];
    Kriteria daftarKriteria[JUMLAH_KRITERIA];

    inisialisasiKriteria(daftarKriteria);
    inputJuri(daftarJuri, daftarKriteria);

    int pilihan;
    do {
        tampilMenu();
        pilihan = bacaAngka("Pilihan menu: ", -1000000, 1000000);
        cout << "\n";
        if (pilihan == 1) tambahPeserta(head, root, counterPeserta, daftarJuri, daftarKriteria);
        else if (pilihan == 2) tampilkanData(head, daftarJuri, daftarKriteria);
        else if (pilihan == 3) ubahData(head, root, daftarJuri, daftarKriteria);
        else if (pilihan == 4) hapusData(head, root, daftarJuri, daftarKriteria);
        else if (pilihan == 5) cariPeserta(head, root, daftarJuri, daftarKriteria);
        else if (pilihan == 6) hitungRataRata(head, daftarKriteria);
        else if (pilihan == 7) tampilRanking(root);
        else if (pilihan == 8) tampilStatistik(head, root);
        else if (pilihan != 0 && !cin.eof()) cout << "Pilihan Tidak Valid\n";
    } while (pilihan != 0 && !cin.eof());

    bebaskanMemori(head, root);
    cout << "Terima kasih. Program selesai.\n";
    return 0;
}