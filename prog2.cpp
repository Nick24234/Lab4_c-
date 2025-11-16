#include <iostream>
#include <fstream>
#include <vector>
#include <thread>
#include <mutex>
#include <locale>
#include <windows.h>

using namespace std;

mutex row_mutex;

struct Block {
    int row_start, row_end;
};

void multiply_block(const vector<vector<int>>& A, const vector<int>& b,
    vector<int>& result, Block blk)
{
    for (int i = blk.row_start; i < blk.row_end; i++) {
        int sum = 0;
        for (int j = 0; j < b.size(); j++) {
            sum += A[i][j] * b[j];
        }
        result[i] = sum;
    }
}

int main() {

    SetConsoleOutputCP(65001);
    SetConsoleCP(65001);
    setlocale(LC_ALL, "ukr");

    ifstream fm("C:\\Users\\nicks\\Desktop\\lab4\\matrix.txt");
    if (!fm) {
        cerr << "Не можу відкрити matrix.txt\n";
        return 1;
    }

    int m, n;
    fm >> m >> n;

    vector<vector<int>> A(m, vector<int>(n));
    for (int i = 0; i < m; i++)
        for (int j = 0; j < n; j++)
            fm >> A[i][j];

    fm.close();


    ifstream fv("C:\\Users\\nicks\\Desktop\\lab4\\vector.txt");
    if (!fv) {
        cerr << "Не можу відкрити vector.txt\n";
        return 1;
    }

    vector<int> b(n);
    for (int i = 0; i < n; i++)
        fv >> b[i];

    fv.close();

    
    int THREADS = 4; 
    vector<int> result(m, 0);
    vector<thread> threads;
    vector<Block> blocks;

    int block_size = m / THREADS;

    for (int t = 0; t < THREADS; t++) {
        Block blk;
        blk.row_start = t * block_size;
        blk.row_end = (t == THREADS - 1) ? m : (t + 1) * block_size;
        blocks.push_back(blk);
    }

    for (int t = 0; t < THREADS; t++) {
        threads.emplace_back(multiply_block, cref(A), cref(b), ref(result), blocks[t]);
    }

    for (auto& th : threads) th.join();

    
    cout << "Результат множення A * b:\n";
    for (int i = 0; i < m; i++)
        cout << result[i] << " ";

    cout << endl;
    return 0;
}
