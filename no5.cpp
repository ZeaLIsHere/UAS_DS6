#include <iostream>
#include <vector>
#include <algorithm>
#include <cmath>

using namespace std;

int interpolationSearch(const vector<int>& arr, int low, int high, int x) {
    int pos;

    while (low <= high && x >= arr[low] && x <= arr[high]) {
        if (low == high) {
            if (arr[low] == x) return low;
            return -1;
        }

        pos = low + (((double)(high - low) / (arr[high] - arr[low])) * (x - arr[low]));

        if (arr[pos] == x)
            return pos;

        if (arr[pos] < x)
            low = pos + 1;

        else
            high = pos - 1;
    }
    return -1;
}

int cariKursiTerdekat(const vector<int>& arr, int kursiTujuan) {
    if (arr.empty()) {
        return -1;
    }

    if (kursiTujuan < arr[0]) {
        return arr[0];
    }
    if (kursiTujuan > arr.back()) {
        return arr.back();
    }

    int kursiTerdekat = arr[0];
    int minDiff = abs(kursiTujuan - arr[0]);

    for (int kursi : arr) {
        int diff = abs(kursiTujuan - kursi);
        if (diff < minDiff) {
            minDiff = diff;
            kursiTerdekat = kursi;
        } else if (diff == minDiff) {
            if (kursi < kursiTerdekat) {
                kursiTerdekat = kursi;
            }
        }
    }
    return kursiTerdekat;
}

int main() {
    int n;
    cout << "Jumlah kursi tersedia: ";
    cin >> n;

    vector<int> availableSeats(n);
    cout << "Nomor kursi tersedia (ascending): ";
    for (int i = 0; i < n; ++i) {
        cin >> availableSeats[i];
    }

    int cariKursi;
    cout << "Nomor kursi yang dicari: ";
    cin >> cariKursi;

    cout << "Mencari Kursi No: " << cariKursi << endl;
    int index = interpolationSearch(availableSeats, 0, n - 1, cariKursi);

    if (index != -1) {
        cout << "Status: Tersedia" << endl;
        cout << "Detail: Ditemukan pada index [" << index << "]" << endl;
    } else {
        cout << "Status: Tidak Tersedia" << endl;
        int closest = cariKursiTerdekat(availableSeats, cariKursi);
        if (closest != -1) {
            cout << "Opsi: Kursi terdekat yang tersedia adalah No. " << closest << endl;
        } else {
            cout << "Opsi: Tidak ada kursi tersedia." << endl;
        }
    }

    return 0;
}
