#include <iostream>
#include <chrono>
#include <iomanip>

using namespace std;

void log(int years, int months, int days) {
    cout << "Usia anda pada tahun ini adalah " << years << " tahun, " << months << " bulan, dan " << days << " hari." << endl;
}

int main() {
    auto now = chrono::system_clock::now();
    time_t now_c = chrono::system_clock::to_time_t(now);
    tm local_time = *localtime(&now_c);

    int hari_sekarang = local_time.tm_mday;
    int bulan_sekarang = local_time.tm_mon + 1;
    int tahun_sekarang = local_time.tm_year + 1900;

    int hari_lahir{};
    int bulan_lahir{};
    int tahun_lahir{};

    cout << "Masukkan tanggal lahir anda: ";
    cin >> hari_lahir;
    cout << "Masukkan bulan kelahiran anda (angka): ";
    cin >> bulan_lahir;
    cout << "Masukkan tahun kelahiran anda: ";
    cin >> tahun_lahir;

    int years = tahun_sekarang - tahun_lahir;
    int months = bulan_sekarang - bulan_lahir;
    int days = hari_sekarang - hari_lahir;

    if (months < 0) {
        years--;
        months += 12;
    }
    if (days < 0) {
        tm prev_month = local_time;
        prev_month.tm_mon -= 1;
        mktime(&prev_month);
        days += 30;
        months--;
    }

    log(years, months, days);
    return 0;
}
