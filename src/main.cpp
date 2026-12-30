#include <bits/stdc++.h>
using namespace std;
ifstream fin("files/input.in");
ofstream fout("files/output.out");
namespace CompProgramming{
    namespace ModularArithmetics{
         inline long long modAbs(long long x, long long m) { 
            return ((x % m) + m) % m; 
        }

        // Addition
        long long modAdd(long long a, long long b, long long m) {
            return modAbs(modAbs(a, m) + modAbs(b, m), m);
        }
        long long modAdd_n(const vector<long long>& A, long long m) {
            long long rez = 0;
            for (long long x : A) {
                rez = modAdd(rez, x, m);
            }
            return rez;
        }

        // Subtraction
        long long modSubtract(long long a, long long b, long long m) {
            return modAbs(modAbs(a, m) - modAbs(b, m), m);
        }
        long long modSubtract_n(const vector<long long>& A, long long m) {
            if (A.empty()) return 0;
            long long rez = modAbs(A[0], m);
            for (size_t i = 1; i < A.size(); i++) {
                rez = modSubtract(rez, A[i], m);
            }
            return rez;
        }

        // Multiplication
        long long modMultiply(long long a, long long b, long long m) {
            return (modAbs(a, m) * modAbs(b, m)) % m;
        }
        long long modMultiply_n(const vector<long long>& A, long long m) {
            long long rez = 1 % m;
            for (long long x : A) {
                rez = modMultiply(rez, x, m);
            }
            return rez;
        }

        // Division (Works for any m where gcd(b, m) == 1)
        long long modDivide(long long a, long long b, long long M) {
            long long m = M, x = 0, y = 1;
            b = modAbs(b, m);
            while (m) {
                long long q = b / m;
                b -= q * m; swap(b, m);
                y -= q * x; swap(x, y);
            }
            return (b == 1 ? (modAbs(a, M) * modAbs(y, M)) % M : -1);
        }

        // Exponentiation
        long long modPower(long long a, long long b, long long m) {
            a = modAbs(a, m);
            if (b == 0) return 1 % m;
            long long half = modPower(a, b / 2, m);
            long long res = (half * half) % m;
            if (b % 2 == 1) res = (res * a) % m;
            return res;
        }

        // Factorial & Inverse Factorial (Assumes fixed prime m)
        long long modFactorial(long long x, long long m) {
            static vector<long long> A = {1 % m};
            while ((long long)A.size() <= x) {
                A.push_back((A.back() * A.size()) % m);
            }
            return A[x];
        }
        long long modInvFactorial(long long x, long long m) {
            static vector<long long> A = {1 % m};
            while ((long long)A.size() <= x) {
                A.push_back((A.back() * modPower(A.size(), m - 2, m)) % m);
            }
            return A[x];
        } 
    };
    namespace Combinatorics{

    };
    namespace DataStructures{

    };
    namespace NumberTheory{

    };
    namespace BigInt{
       
    };
};
void solve();
int main(){
    long long t;
    fin>>t;
    while(t--){
        solve();
    }
    return 0;    
}
