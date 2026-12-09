#include <iostream>
#include <string>
#include <vector>
using namespace std;

int main() {
    int n, m;
    cin >> n >> m;

    vector<string> guess(n), fb(n);
    for (int i = 0; i < n; i++) {
        cin >> guess[i] >> fb[i];
    }

    vector<string> words(m);
    for (int i = 0; i < m; i++) {
        cin >> words[i];
    }

    // --- parsing done, everything is loaded ---
    // sanity check that it read correctly:
    cerr << "n=" << n << " m=" << m << "\n";
    for (int i = 0; i < n; i++)
        cerr << "guess " << i << ": [" << guess[i] << "] [" << fb[i] << "]\n";
    for (int i = 0; i < m; i++)
        cerr << "word  " << i << ": [" << words[i] << "]\n";
}
