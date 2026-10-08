#include <bits/stdc++.h>
using namespace std;

struct point
{
    int x, y;
    bool operator==(point const &t) const
    {
        return x == t.x && y == t.y;
    }
};

int orientation(point &a, point &b, point &c)
{
    int val = a.x * (b.y - c.y) + b.x * (c.y - a.y) + c.x * (a.y - b.y);
    if (val == 0)
        return 0;
    return (val > 0) ? 1 : 2;
}

bool clockwise(point &a, point &b, point &c)
{
    return orientation(a, b, c) == 1;
}

bool collinear(point &a, point &b, point &c)
{
    return orientation(a, b, c) == 0;
}

vector<point> convex_hull(vector<point> &points)
{
    int n = points.size();
    if (n < 3)
        return {};
    point p0 = points[0];
    for (int i = 1; i < n; i++)
    {
        if (points[i].y < p0.y || (points[i].y == p0.y && points[i].x < p0.x))
            p0 = points[i];
    }
    sort(points.begin(), points.end(), [&p0](point &a, point &b)
         {
        int o=orientation(p0, a, b);
        if(o==0)
            return (p0.x-a.x)*(p0.x-a.x)+(p0.y-a.y)*(p0.y-a.y)<(p0.x-b.x)*(p0.x-b.x)+(p0.y-b.y)*(p0.y-b.y);
        return o==1; });

    vector<point> hull;
    for (int i = 0; i < n; i++)
    {
        while (hull.size() > 1 && clockwise(hull[hull.size() - 2], hull.back(), points[i]))
            hull.pop_back();
        hull.push_back(points[i]);
    }
    if (hull.size() == 2 && hull[0] == hull[1])
        hull.pop_back();
    return hull;
}
