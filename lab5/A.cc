#include <bits/stdc++.h>
using namespace std;

typedef long long ll;

struct Point
{
     ll x, y;
};

inline ll dist2(const Point &a, const Point &b)
{
     ll dx = a.x - b.x;
     ll dy = a.y - b.y;
     return dx * dx + dy * dy;
}

pair<ll, ll> mergeBest(pair<ll, ll> A, pair<ll, ll> B)
{
     vector<ll> v;

     if (A.first != LLONG_MAX)
          v.push_back(A.first);
     if (A.second != LLONG_MAX)
          v.push_back(A.second);
     if (B.first != LLONG_MAX)
          v.push_back(B.first);
     if (B.second != LLONG_MAX)
          v.push_back(B.second);

     sort(v.begin(), v.end());
     v.erase(unique(v.begin(), v.end()), v.end());

     ll d1 = LLONG_MAX, d2 = LLONG_MAX;
     if (!v.empty())
          d1 = v[0];
     if (v.size() > 1)
          d2 = v[1];

     return make_pair(d1, d2);
}

pair<ll, ll> solve(vector<Point> &pts, int l, int r)
{
     if (r - l <= 3)
     {
          ll d1 = LLONG_MAX, d2 = LLONG_MAX;

          for (int i = l; i <= r; i++)
          {
               for (int j = i + 1; j <= r; j++)
               {
                    ll d = dist2(pts[i], pts[j]);

                    if (d < d1)
                    {
                         if (d != d1)
                              d2 = d1;
                         d1 = d;
                    }
                    else if (d > d1 && d < d2)
                    {
                         d2 = d;
                    }
               }
          }

          sort(pts.begin() + l, pts.begin() + r + 1,
               [](const Point &a, const Point &b)
               {
                    return a.y < b.y;
               });

          return make_pair(d1, d2);
     }

     int mid = (l + r) / 2;
     ll midx = pts[mid].x;

     pair<ll, ll> left = solve(pts, l, mid);
     pair<ll, ll> right = solve(pts, mid + 1, r);

     pair<ll, ll> best = mergeBest(left, right);
     ll d1 = best.first;
     ll d2 = best.second;

     inplace_merge(pts.begin() + l, pts.begin() + mid + 1, pts.begin() + r + 1,
                   [](const Point &a, const Point &b)
                   {
                        return a.y < b.y;
                   });

     vector<Point> strip;
     ll limit = (d2 == LLONG_MAX ? d1 : d2);

     for (int i = l; i <= r; i++)
     {
          ll dx = pts[i].x - midx;
          if (dx * dx <= limit)
               strip.push_back(pts[i]);
     }

     int m = strip.size();

     for (int i = 0; i < m; i++)
     {
          for (int j = i + 1; j < m; j++)
          {
               ll dy = strip[j].y - strip[i].y;
               if (dy * dy > limit)
                    break;

               ll d = dist2(strip[i], strip[j]);

               if (d < d1)
               {
                    if (d != d1)
                         d2 = d1;
                    d1 = d;
               }
               else if (d > d1 && d < d2)
               {
                    d2 = d;
               }

               limit = d2;
          }
     }

     return make_pair(d1, d2);
}

int main()
{
     ios::sync_with_stdio(false);
     cin.tie(NULL);

     int N;
     cin >> N;

     vector<Point> pts(N);
     for (int i = 0; i < N; i++)
          cin >> pts[i].x >> pts[i].y;

     if (N < 3)
     {
          cout << -1;
          return 0;
     }

     sort(pts.begin(), pts.end(),
          [](const Point &a, const Point &b)
          {
               return a.x < b.x;
          });

     pair<ll, ll> ans = solve(pts, 0, N - 1);

     if (ans.second == LLONG_MAX)
     {
          cout << -1;
     }
     else
     {
          cout << fixed << setprecision(6)
               << sqrt((long double)ans.second);
     }

     return 0;
}
