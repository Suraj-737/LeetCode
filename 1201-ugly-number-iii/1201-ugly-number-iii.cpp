class Solution {
public:
    using ll = long long;
    using lll = __int128;

    lll lcm(lll a, lll b) {
        return a / gcd((ll)a, (ll)b) * b;
    }

    int nthUglyNumber(int n, int a, int b, int c) {
        lll ab = lcm(a, b);
        lll bc = lcm(b, c);
        lll ac = lcm(a, c);
        lll abc = lcm(ab, c);

        auto count = [&](ll x) {
            return (lll)x/a + x/b + x/c
                 - x/ab - x/bc - x/ac
                 + x/abc;
        };

        ll low = 1, high = 2000000000LL;

        while(low < high) {
            ll mid = low + (high - low) / 2;

            if(count(mid) >= n)
                high = mid;
            else
                low = mid + 1;
        }

        return low;
    }
};