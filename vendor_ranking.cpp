#include <iostream>
#include <vector>
#include <string>
using namespace std;

// One vendor record
struct Vendor {
    int    id;
    string name;
    int    dues;      // in thousands of shillings
};

// ---------- Merge two sorted halves: a[lo..mid] and a[mid+1..hi] ----------
// byDues = true  -> highest dues first (ties keep original order)
// byDues = false -> smallest ID first
bool comesFirst(Vendor x, Vendor y, bool byDues) {
    if (byDues) return x.dues > y.dues;   // strict > keeps the sort stable
    else        return x.id   < y.id;
}

void merge(vector<Vendor>& a, int lo, int mid, int hi, bool byDues) {
    vector<Vendor> temp;
    int i = lo, j = mid + 1;

    while (i <= mid && j <= hi) {
        if (comesFirst(a[j], a[i], byDues))   // right wins ONLY if strictly better
            temp.push_back(a[j++]);
        else                                  // tie -> take LEFT (keeps payment order)
            temp.push_back(a[i++]);
    }
    while (i <= mid) temp.push_back(a[i++]);  // copy leftovers
    while (j <= hi)  temp.push_back(a[j++]);

    for (int k = 0; k < (int)temp.size(); k++)
        a[lo + k] = temp[k];                  // copy back
}

// ---------- Merge sort ----------
void mergeSort(vector<Vendor>& a, int lo, int hi, bool byDues) {
    if (lo >= hi) return;                     // 0 or 1 item: already sorted
    int mid = (lo + hi) / 2;
    mergeSort(a, lo, mid, byDues);
    mergeSort(a, mid + 1, hi, byDues);
    merge(a, lo, mid, hi, byDues);
}

// ---------- Binary search by ID (list must be sorted by ID) ----------
int findById(vector<Vendor>& a, int id) {
    int lo = 0, hi = (int)a.size() - 1;       // empty list: hi = -1, loop never runs
    while (lo <= hi) {
        int mid = lo + (hi - lo) / 2;
        if (a[mid].id == id)      return mid;
        else if (a[mid].id < id)  lo = mid + 1;
        else                      hi = mid - 1;
    }
    return -1;                                // not found
}

int main() {
    // Eight records in the order the payments were received
    vector<Vendor> reg;
    reg.push_back({101, "Akello",  45});
    reg.push_back({102, "Babirye", 20});
    reg.push_back({103, "Ochieng", 35});
    reg.push_back({104, "Dembe",   20});
    reg.push_back({105, "Ekwaru",  50});
    reg.push_back({106, "Faith",   10});
    reg.push_back({107, "Gulu",    35});
    reg.push_back({108, "Hassan",  15});

    // 1. Rank highest to lowest dues
    vector<Vendor> ranked = reg;
    if (!ranked.empty()) mergeSort(ranked, 0, (int)ranked.size() - 1, true);

    cout << "Ranking:\n";
    for (int i = 0; i < (int)ranked.size(); i++)
        cout << i + 1 << ". " << ranked[i].name << " " << ranked[i].dues << "\n";

    // 2. Find a vendor by ID (needs a copy sorted by ID)
    vector<Vendor> byId = reg;
    if (!byId.empty()) mergeSort(byId, 0, (int)byId.size() - 1, false);

    int pos = findById(byId, 107);
    if (pos != -1) cout << "\nID 107 is " << byId[pos].name << "\n";
    else           cout << "\nID 107 not found\n";

    pos = findById(byId, 999);
    if (pos == -1) cout << "ID 999 not found\n";

    // 3. Empty register must not crash
    vector<Vendor> empty;
    if (!empty.empty()) mergeSort(empty, 0, (int)empty.size() - 1, true);
    cout << "\nEmpty register: size " << empty.size()
         << ", find ID 5 -> " << findById(empty, 5) << "\n";
    return 0;
}