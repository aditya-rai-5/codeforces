#include <bits/stdc++.h>
using namespace std;

string trim(string s)
{
     int i = 0;
     while (i < (int)s.size() - 1 && s[i] == '0')
          i++;
     return s.substr(i);
}
string add(string a, string b)
{
     if ((int)a.size() < (int)b.size())
          swap(a, b);

     reverse(a.begin(), a.end());
     reverse(b.begin(), b.end());

     string result = "";
     int carry = 0;

     for (int i = 0; i < (int)a.size(); i++)
     {
          int x = a[i] - '0';
          int y = (i < (int)b.size()) ? b[i] - '0' : 0;

          int sum = x + y + carry;
          result += (sum % 10) + '0';
          carry = sum / 10;
     }

     if (carry)
          result += carry + '0';

     reverse(result.begin(), result.end());
     return trim(result);
}
string subtract(string a, string b)
{
     reverse(a.begin(), a.end());
     reverse(b.begin(), b.end());

     string result = "";
     int borrow = 0;

     for (int i = 0; i < (int)a.size(); i++)
     {
          int x = a[i] - '0' - borrow;
          int y = (i < (int)b.size()) ? b[i] - '0' : 0;

          if (x < y)
          {
               x += 10;
               borrow = 1;
          }
          else
          {
               borrow = 0;
          }

          result += (x - y) + '0';
     }

     reverse(result.begin(), result.end());
     return trim(result);
}
string shift(string s, int k)
{
     if (s == "0")
          return s;
     return s + string(k, '0');
}

string karatsuba(string A, string B)
{
     A = trim(A);
     B = trim(B);
     int n = max(A.size(), B.size());
     if (n == 1)
     {
          int product = (A[0] - '0') * (B[0] - '0');
          return to_string(product);
     }
     while ((int)A.size() < n)
          A = "0" + A;
     while ((int)B.size() < n)
          B = "0" + B;
     int m = n / 2;
     string a = A.substr(0, n - m);
     string b = A.substr(n - m);
     string c = B.substr(0, n - m);
     string d = B.substr(n - m);
     string ac = karatsuba(a, c);
     string bd = karatsuba(b, d);
     string a_plus_b = add(a, b);
     string c_plus_d = add(c, d);
     string ab_cd = karatsuba(a_plus_b, c_plus_d);
     string middle = subtract(subtract(ab_cd, ac), bd);
     string result = add(
         add(shift(ac, 2 * m),
             shift(middle, m)),
         bd);

     return trim(result);
}

int main()
{
     ;
     int n;
     cin >> n;

     string A, B;
     cin >> A >> B;

     cout << karatsuba(A, B) << endl;

     return 0;
}