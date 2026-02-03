#include <iostream>
#include <ctime>
#include <string>

using namespace std;

template <typename T>
class Drum {
private:
    T* items;
    int size;
    int head;

public:
    Drum(T* data, int s) : size(s), head(0) {
        items = new T[size];
        for (int i = 0; i < size; ++i) items[i] = data[i];
    }

    ~Drum() { delete[] items; }

    void rotate() {
        head = (head + rand() % 50 + 1) % size;
    }

    T getResult() const { return items[head]; }
};

int main() {
    srand(time(0));

    int s1[] = { 1, 2, 3, 4, 5 };
    int s2[] = { 3, 5, 1, 4, 2 };
    int s3[] = { 5, 4, 3, 2, 1 };

    Drum<int> d1(s1, 5);
    Drum<int> d2(s2, 5);
    Drum<int> d3(s3, 5);

    cout << "--- SLOT MACHINE ---" << endl;
    cout << "Enter - play, any key - exit" << endl;

    string input;
    while (true) {
        getline(cin, input);

        if (!input.empty()) {
            cout << "Exiting..." << endl;
            break;
        }

        d1.rotate(); d2.rotate(); d3.rotate();

        int r1 = d1.getResult();
        int r2 = d2.getResult();
        int r3 = d3.getResult();

        cout << "Result: [ " << r1 << " | " << r2 << " | " << r3 << " ]";

        if (r1 == r2 && r2 == r3) cout << " -> Jackpot!";
        else if (r1 == r2 || r2 == r3 || r1 == r3) cout << " -> Pair";
        else cout << " -> Loss";
        cout << endl;
    }

    return 0;
}