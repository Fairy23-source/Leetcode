
class Solution {
public:
    using ll = long long;

    struct Line {
        ll m, b;

        ll eval(ll x) {
            return m * x + b;
        }
    };

    bool bad(Line a, Line b, Line c) {
        return (__int128)(b.b - a.b) * (b.m - c.m)
             >= (__int128)(c.b - b.b) * (a.m - b.m);
    }

    long long minimumCost(vector<int>& nums,
                          vector<int>& cost, int k) {
        int n = nums.size();

        vector<ll> p(n + 1, 0), c(n + 1, 0);

        for (int i = 1; i <= n; i++) {
            p[i] = p[i - 1] + nums[i - 1];
            c[i] = c[i - 1] + cost[i - 1];
        }

        const ll INF = LLONG_MAX / 4;

        vector<ll> prev(n + 1, INF), cur(n + 1, INF);

        prev[0] = 0;

        ll ans = INF;

        for (int t = 1; t <= n; t++) {
            fill(cur.begin(), cur.end(), INF);

            deque<Line> hull;

            for (int r = t; r <= n; r++) {

                if (prev[r - 1] != INF) {
                    Line nw = {-c[r - 1], prev[r - 1]};

                    while (hull.size() >= 2 &&
                           bad(hull[hull.size() - 2],
                               hull.back(), nw)) {
                        hull.pop_back();
                    }

                    hull.push_back(nw);
                }

                ll x = p[r] + 1LL * k * t;

                while (hull.size() >= 2 &&
                       hull[0].eval(x) >= hull[1].eval(x)) {
                    hull.pop_front();
                }

                if (!hull.empty()) {
                    cur[r] = x * c[r] + hull.front().eval(x);
                }
            }

            ans = min(ans, cur[n]);
            prev.swap(cur);
        }

        return ans;
    }
};
