
#include <iostream>
#include <string>
#include <cstdlib>
using namespace std;

string namaRute[3] = {"Malang - Surabaya", "Malang - Pasuruan", "Malang - Jombang"};
string ruteInggris[3] = {"Malang to Surabaya", "Malang to Pasuruan", "Malang to Jombang"};
int tarif[3] = {35000, 20000, 25000};

int riwayatRute[100];
int riwayatJumlah[100];
int riwayatTotal[100];
int banyakTransaksi = 0;

int ambilTarif(int pilihan) {
    if (pilihan < 1 || pilihan > 3) {
        return -1;
    }
    return tarif[pilihan - 1];
}

int hitungTotal(int harga, int jumlah) {
    return harga * jumlah;
}

string rupiah(int angka) {
    string s = to_string(angka);
    string hasil = "";
    int hitung = 0;
    for (int i = s.length() - 1; i >= 0; i--) {
        hasil = s[i] + hasil;
        hitung++;
        if (hitung % 3 == 0 && i != 0) {
            hasil = "." + hasil;
        }
    }
    return "Rp" + hasil;
}

bool angkaSemua(string s) {
    if (s.length() == 0) return false;
    for (int i = 0; i < s.length(); i++) {
        if (s[i] < '0' || s[i] > '9') return false;
    }
    return true;
}

int inputAngka(string teks, int minimal, int maksimal) {
    string masukan;
    while (true) {
        cout << teks;
        if (!getline(cin, masukan)) {
            exit(0);   
        }

        while (masukan.length() > 0 && masukan[0] == ' ') masukan.erase(0, 1);
        while (masukan.length() > 0 && masukan[masukan.length() - 1] == ' ') masukan.erase(masukan.length() - 1, 1);

        if (masukan == "") {
            cout << "Input tidak boleh kosong! (Input can't be empty)\n";
        } else if (masukan[0] == '-') {
            cout << "Tidak boleh negatif! (Can't be negative)\n";
        } else if (!angkaSemua(masukan)) {
            cout << "Harus berupa angka! (Numbers only)\n";
        } else if (masukan.length() > 8) {
            cout << "Angkanya terlalu besar!\n";
        } else {
            int angka = atoi(masukan.c_str());
            if (angka < minimal || angka > maksimal) {
                cout << "Masukkan angka " << minimal << " sampai " << maksimal << "\n";
            } else {
                return angka;
            }
        }
    }
}

void tampilRute() {
    cout << "\n=== DAFTAR RUTE (Route List) ===\n";
    for (int i = 0; i < 3; i++) {
        cout << i + 1 << ". " << namaRute[i] << " - " << rupiah(tarif[i])
             << " (" << ruteInggris[i] << ")\n";
    }
}

void tampilPetunjuk() {
    cout << "\n=== PETUNJUK (Instructions) ===\n";
    cout << "1. Pilih menu 1 untuk memesan tiket (Choose 1 to book)\n";
    cout << "2. Pilih nomor tujuan 1-3 (Choose destination 1-3)\n";
    cout << "3. Isi jumlah penumpang 1-40 (Enter number of passengers)\n";
    cout << "4. Lihat ringkasan dan total bayar (See the summary and total)\n";
}

void pesanTiket() {
    if (banyakTransaksi >= 100) {
        cout << "Data transaksi penuh!\n";
        return;
    }

    tampilRute();
    int pilihan = inputAngka("Pilih tujuan (1-3): ", 1, 3);
    int jumlah = inputAngka("Jumlah penumpang (Passengers): ", 1, 40);

    int harga = ambilTarif(pilihan);
    int total = hitungTotal(harga, jumlah);

    riwayatRute[banyakTransaksi] = pilihan - 1;
    riwayatJumlah[banyakTransaksi] = jumlah;
    riwayatTotal[banyakTransaksi] = total;
    banyakTransaksi++;

    cout << "\n===== RINGKASAN PEMESANAN (Booking Summary) =====\n";
    cout << "Tujuan         : " << namaRute[pilihan - 1] << "\n";
    cout << "Tarif          : " << rupiah(harga) << "\n";
    cout << "Jumlah         : " << jumlah << " orang\n";
    cout << "Total Bayar    : " << rupiah(total) << "\n";
    cout << "=================================================\n";
    cout << "Terima kasih! (Thank you!)\n";
}

void rekapTransaksi() {
    if (banyakTransaksi == 0) {
        cout << "\nBelum ada transaksi.\n";
        return;
    }

    int pendapatan = 0;
    cout << "\n=== REKAP TRANSAKSI ===\n";
    for (int i = 0; i < banyakTransaksi; i++) {
        cout << i + 1 << ". " << namaRute[riwayatRute[i]] << " | "
             << riwayatJumlah[i] << " orang | " << rupiah(riwayatTotal[i]) << "\n";
        pendapatan = pendapatan + riwayatTotal[i];
    }
    cout << "Total pendapatan: " << rupiah(pendapatan) << "\n";
}

void cekAnggaran() {
    tampilRute();
    int pilihan = inputAngka("Pilih tujuan (1-3): ", 1, 3);
    int anggaran = inputAngka("Anggaran (Rp): ", 1, 10000000);

    int harga = ambilTarif(pilihan);
    int maksimal = anggaran / harga;
    int sisa = anggaran - hitungTotal(harga, maksimal);

    cout << "\nModel: " << harga << "x <= " << anggaran << "\n";
    cout << "Maksimal penumpang: " << maksimal << " orang\n";
    cout << "Sisa anggaran     : " << rupiah(sisa) << "\n";
}

int main() {
    cout << "===== PEMESANAN TIKET BUS DIGITAL =====\n";
    cout << "      (Digital Bus Ticket Booking)\n";
    tampilPetunjuk();

    int menu;
    do {
        cout << "\n--- MENU ---\n";
        cout << "1. Pesan Tiket (Book Ticket)\n";
        cout << "2. Rekap Transaksi\n";
        cout << "3. Cek Anggaran (Budget)\n";
        cout << "4. Petunjuk (Help)\n";
        cout << "0. Keluar (Exit)\n";
        menu = inputAngka("Pilih menu: ", 0, 4);

        if (menu == 1) {
            pesanTiket();
        } else if (menu == 2) {
            rekapTransaksi();
        } else if (menu == 3) {
            cekAnggaran();
        } else if (menu == 4) {
            tampilPetunjuk();
        }
    } while (menu != 0);

    cout << "Sampai jumpa! (Goodbye!)\n";
    return 0;
}
