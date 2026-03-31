#include <iostream>
#include <vector>
#include <algorithm>
#include <chrono>
#include <iomanip>
#include <string>
#include <random>
using namespace std;
using namespace std::chrono;

double calcular_valor(const vector<double>& v, const vector<double>& x) {
    double total = 0.0;
    for (size_t i = 0; i < v.size(); i++) {
        total += v[i] * x[i];
    }
    return total;
}


//codigo de las transparencias
vector<double> knapsack_simple(const vector<double>& v, const vector<double>& w, double W) {
    int n = v.size();
    vector<double> x(n, 0.0);
    vector<unsigned> idx(n);
    
    for (unsigned i = 0; i < n; i++) {
        idx[i] = i;
    }

    sort(idx.begin(), idx.end(), [&v, &w](unsigned x, unsigned y) {
        return v[x] / w[x] > v[y] / w[y];
    });

    for (unsigned i = 0; i < n; i++) {
        if (W <= 0) break;

        unsigned id = idx[i];
        if (w[id] <= W) {
            x[id] = 1.0;
            W -= w[id];
        } else {
            x[id] = W / w[id];
            W = 0;
            break;
        }
    }

    return x;
}


vector<double> knapsack_optimized(const vector<double>& v, const vector<double>& w, double W) {
    int n = v.size();
    vector<double> x(n, 0.0);
    vector<bool> usado(n, false);

    for (int i = 0; i < n; i++) {
        int mejor_index = -1;
        double max_dens = -1.0;

        for (int j = 0; j < n; j++) {
            if (!usado[j]) {
                double d_actual = v[j] / w[j];
                if (d_actual > max_dens) {
                    max_dens = d_actual;
                    mejor_index = j;
                }
            }
        }

        if (mejor_index == -1 || W <= 0) {
            break;
        }

        usado[mejor_index] = true;

        if (w[mejor_index] <= W) {
            x[mejor_index] = 1.0;
            W -= w[mejor_index];
        } 
        else {
            x[mejor_index] = W / w[mejor_index];
            W = 0;
            break;
        }
    }
    return x;
}

void print_sol(const vector<double>& x) {
    cout << "{ ";
    for (size_t i = 0; i < x.size(); i++) {
        if (i < 3) cout << fixed << setprecision(2) << x[i] << (i == x.size() - 1 ? "" : ", ");
        else { cout << "..."; break; }
    }
    cout << " }";
}

void run_test(string name, const vector<double>& v, const vector<double>& w, double W) {
    cout << "\nTEST: " << left << setw(25) << name << " (N=" << v.size() << ")" << endl;

    auto s1 = high_resolution_clock::now();
    vector<double> r1 = knapsack_simple(v, w, W);
    auto e1 = high_resolution_clock::now();
    auto d1 = duration_cast<nanoseconds>(e1 - s1).count();

    auto s2 = high_resolution_clock::now();
    vector<double> r2 = knapsack_optimized(v, w, W);
    auto e2 = high_resolution_clock::now();
    auto d2 = duration_cast<nanoseconds>(e2 - s2).count();

    double val1 = calcular_valor(v, r1);
    double val2 = calcular_valor(v, r2);

    cout << "  simple    : "; print_sol(r1); 
    cout << " | Valor max: " << setw(8) << val1 << " | " << setw(10) << d1 << " ns" << endl;
    
    cout << "  optimized : "; print_sol(r2); 
    cout << " | Valor max: " << setw(8) << val2 << " | " << setw(10) << d2 << " ns" << endl;
    
    cout << "  RESULTADO : ";
    if (d1 < d2) cout << "simple gana" << endl;
    else if (d2 < d1) cout << "optimized gana" << endl;
    else cout << "empate" << endl;
}
int main() {
    run_test("SHORT", {49, 40, 20}, {6, 5, 2}, 12);

    vector<double> v_ord, w_ord;
    for (int i = 100; i > 0; i--) { v_ord.push_back(i * 10); w_ord.push_back(i); }
    run_test("ORDERED (Best first)", v_ord, w_ord, 50);

    vector<double> v_rand, w_rand;
    mt19937 rng(42);
    uniform_real_distribution<double> dist(1, 100);
    for (int i = 0; i < 500; i++) { v_rand.push_back(dist(rng)); w_rand.push_back(dist(rng)); }
    run_test("RANDOM LARGE", v_rand, w_rand, 500);

    vector<double> v_inv, w_inv;
    for (int i = 1; i <= 100; i++) { v_inv.push_back(i); w_inv.push_back(100); }
    run_test("INVERTED DENSITY", v_inv, w_inv, 200);

    return 0;
}