/*
Problem: Learning Bitwise Operations (2301C)
Codeforces: https://codeforces.com/problemset/problem/2301/C
Language: C++17 (GCC 7-32)
Verdict: Accepted
Time: 421 ms ms
Memory: 16 KB KB
Approach: Sliding Window Technique
Author: KRISHNADEV_SHARMA
Synced by CodeCrus: https://github.com/Krishnadev-sharma/CodeForces-Problems
*/

#pragma GCC optimize("O3")
#include <bits/stdc++.h>
using namespace std;
typedef long long ll;
typedef unsigned long long ull;
#ifndef TL_SEC
#define TL_SEC 1.5
#endif

static double envd(const char*, double d) { return d; }

static const int MAXN = 500;
static const int SH = 13;

static chrono::steady_clock::time_point T_START;
static inline double nowSec() {
    return chrono::duration<double>(chrono::steady_clock::now() - T_START).count();
}

static ull s0 = 0x123456789abcdefULL, s1 = 0xfedcba987654321ULL;
static inline ull rng() {
    ull x = s0, y = s1;
    s0 = y;
    x ^= x << 23;
    s1 = x ^ y ^ (x >> 17) ^ (y >> 26);
    return s1 + y;
}
static inline uint32_t rnd(uint32_t n) { return (uint32_t)(((rng() >> 32) * (ull)n) >> 32); }
static int N;
static ll L0, B;
static ll Qt;
static ll O[MAXN], pin_[MAXN], pout_[MAXN];
static int W[MAXN * MAXN];
static int lo_[MAXN], hi_[MAXN];
static int sOff[MAXN + 1], pOff[MAXN + 1];
static vector<int> sAdj, pAdj;
static ll constPout;
static double invB;
static int ord_[MAXN], posn[MAXN];
static ll PO[MAXN + 1], PP[MAXN + 1];
static ll curCost, curG, curE;
static double curRaw;
static int bestOrd[MAXN];
static double bestRaw = -1e300;
static bool haveBest = false;

static const int KC = 8;
static int candP[MAXN * KC], candS[MAXN * KC];
static int K_;

static inline double rawF(ll c, ll g, ll e) {
    return log((double)(Qt + g + 1)) - (double)c * invB - 2e-6 * (double)e;
}

static void rebuild() {
    PO[0] = PP[0] = 0;
    ll c = constPout;
    for (int k = 0; k < N; k++) {
        int v = ord_[k];
        posn[v] = k;
        c += pin_[v] * (L0 + PO[k]);
        PO[k + 1] = PO[k] + O[v];
        PP[k + 1] = PP[k] + pin_[v];
    }
    curCost = c;
    ll g = 0, e = 0;
    for (int k = 0; k + 1 < N; k++) {
        int w = W[ord_[k] * N + ord_[k + 1]];
        g += w >> SH;
        e += w & ((1 << SH) - 1);
    }
    curG = g;
    curE = e;
    curRaw = rawF(curCost, curG, curE);
}

static inline void saveBestIfBetter() {
    if (curCost <= B && curRaw > bestRaw + 1e-13) {
        bestRaw = curRaw;
        haveBest = true;
        memcpy(bestOrd, ord_, sizeof(int) * N);
    }
}

struct Mv {
    int type;  // 0: exchange adjacent blocks [i..j] [j+1..k]; 1: swap positions i<j (j>=i+2)
    int i, j, k;
    ll dC, dG, dE;
};

static inline void splitD(ll d, ll& dS, ll& dR) {
    dR = ((d + 4096) & 8191) - 4096;
    dS = (d - dR) / 8192;
}

static inline void evalMove(Mv& m) {
    if (m.type == 0) {
        int i = m.i, j = m.j, k = m.k;
        ll OA = PO[j + 1] - PO[i], OB = PO[k + 1] - PO[j + 1];
        ll PA = PP[j + 1] - PP[i], PBv = PP[k + 1] - PP[j + 1];
        m.dC = OB * PA - OA * PBv;
        int a0 = ord_[i], a1 = ord_[j], b0 = ord_[j + 1], b1 = ord_[k];
        ll d = (ll)W[b1 * N + a0] - W[a1 * N + b0];
        if (i > 0) {
            int p = ord_[i - 1];
            d += (ll)W[p * N + b0] - W[p * N + a0];
        }
        if (k < N - 1) {
            int q = ord_[k + 1];
            d += (ll)W[a1 * N + q] - W[b1 * N + q];
        }
        splitD(d, m.dG, m.dE);
    } else {
        int a = m.i, b = m.j;
        int x = ord_[a], y = ord_[b], m0 = ord_[a + 1], m1 = ord_[b - 1];
        ll Ox = O[x], Oy = O[y], px = pin_[x], py = pin_[y];
        ll OM = PO[b] - PO[a + 1], PM = PP[b] - PP[a + 1];
        m.dC = (Oy - Ox) * PM + Oy * px - Ox * py + OM * (px - py);
        ll d = (ll)W[y * N + m0] + W[m1 * N + x] - W[x * N + m0] - W[m1 * N + y];
        if (a > 0) {
            int p = ord_[a - 1];
            d += (ll)W[p * N + y] - W[p * N + x];
        }
        if (b < N - 1) {
            int q = ord_[b + 1];
            d += (ll)W[x * N + q] - W[y * N + q];
        }
        splitD(d, m.dG, m.dE);
    }
}

static inline bool validMove(const Mv& m) {
    if (m.type == 0) {
        int i = m.i, j = m.j, k = m.k;
        int lenA = j - i + 1, lenB = k - j;
        for (int t = i; t <= j; t++)
            if (t + lenB > hi_[ord_[t]]) return false;
        for (int t = j + 1; t <= k; t++)
            if (t - lenA < lo_[ord_[t]]) return false;
        if (lenA <= lenB) {
            for (int t = i; t <= j; t++) {
                int u = ord_[t];
                for (int e = sOff[u]; e < sOff[u + 1]; e++) {
                    int pv = posn[sAdj[e]];
                    if (pv > j && pv <= k) return false;
                }
            }
        } else {
            for (int t = j + 1; t <= k; t++) {
                int v = ord_[t];
                for (int e = pOff[v]; e < pOff[v + 1]; e++) {
                    int pu = posn[pAdj[e]];
                    if (pu >= i && pu <= j) return false;
                }
            }
        }
        return true;
    } else {
        int a = m.i, b = m.j;
        int x = ord_[a], y = ord_[b];
        if (b > hi_[x] || b < lo_[x]) return false;
        if (a > hi_[y] || a < lo_[y]) return false;
        for (int e = sOff[x]; e < sOff[x + 1]; e++)
            if (posn[sAdj[e]] <= b) return false;
        for (int e = pOff[y]; e < pOff[y + 1]; e++)
            if (posn[pAdj[e]] >= a) return false;
        return true;
    }
}

static void applyMove(const Mv& m) {
    if (m.type == 0) {
        int i = m.i, j = m.j, k = m.k;
        int lenA = j - i + 1, lenB = k - j;
        int tmp[MAXN];
        memcpy(tmp, ord_ + i, sizeof(int) * (k - i + 1));
        for (int t = 0; t < lenB; t++) ord_[i + t] = tmp[lenA + t];
        for (int t = 0; t < lenA; t++) ord_[i + lenB + t] = tmp[t];
        for (int t = i; t <= k; t++) {
            int v = ord_[t];
            posn[v] = t;
            PO[t + 1] = PO[t] + O[v];
            PP[t + 1] = PP[t] + pin_[v];
        }
    } else {
        int a = m.i, b = m.j;
        swap(ord_[a], ord_[b]);
        for (int t = a; t <= b; t++) {
            int v = ord_[t];
            posn[v] = t;
            PO[t + 1] = PO[t] + O[v];
            PP[t + 1] = PP[t] + pin_[v];
        }
    }
}

static inline void setInsert(Mv& m, int a, int b) {
    m.type = 0;
    if (b < a) {
        m.i = b; m.j = a - 1; m.k = a;
    } else {
        m.i = a; m.j = a; m.k = b;
    }
}

// move-mix thresholds (cumulative, out of 100)
static int P_INS = 30, P_GINS = 55, P_BLK = 65, P_GBLK = 80, P_SWP = 88;

static inline bool genMove(Mv& m) {
    uint32_t r = rnd(100);
    if (r < (uint32_t)P_GINS) {
        int a = rnd(N), x = ord_[a];
        int wl = lo_[x], wr = hi_[x];
        for (int e = pOff[x]; e < pOff[x + 1]; e++) wl = max(wl, posn[pAdj[e]] + 1);
        for (int e = sOff[x]; e < sOff[x + 1]; e++) wr = min(wr, posn[sAdj[e]] - 1);
        int b;
        if (r < (uint32_t)P_INS) {
            int L = a - wl, R = wr - a;
            if (L + R == 0) return false;
            bool left;
            if (L == 0) left = false;
            else if (R == 0) left = true;
            else left = rng() & 1;
            int lim = left ? L : R;
            int d = 1 + rnd(1 + rnd(lim));
            b = left ? a - d : a + d;
        } else {
            if (rng() & 1) {
                int y = candP[x * K_ + rnd(K_)];
                int p = posn[y];
                b = (p < a) ? p + 1 : p;
            } else {
                int z = candS[x * K_ + rnd(K_)];
                int q = posn[z];
                b = (q < a) ? q : q - 1;
            }
            if (b == a || b < wl || b > wr) return false;
        }
        setInsert(m, a, b);
        return true;
    }
    if (r < (uint32_t)P_BLK) {
        int lenA, lenB;
        int lim = N - 3;
        if (lim < 1) return false;
        if (rng() & 1) {
            lenA = 1 + rnd(3);
            lenB = 1 + rnd(1 + rnd(lim));
        } else {
            lenB = 1 + rnd(3);
            lenA = 1 + rnd(1 + rnd(lim));
        }
        if (lenA + lenB > N) return false;
        int i = rnd(N - lenA - lenB + 1);
        m.type = 0; m.i = i; m.j = i + lenA - 1; m.k = i + lenA + lenB - 1;
        return true;
    }
    if (r < (uint32_t)P_GBLK) {
        int len = 2 + rnd(2);
        if (len >= N) return false;
        int i = rnd(N - len + 1), j = i + len - 1;
        m.type = 0;
        if (rng() & 1) {
            int y = candP[ord_[i] * K_ + rnd(K_)];
            int p = posn[y];
            if (p > j) { m.i = i; m.j = j; m.k = p; }
            else if (p < i - 1) { m.i = p + 1; m.j = i - 1; m.k = j; }
            else return false;
        } else {
            int z = candS[ord_[j] * K_ + rnd(K_)];
            int q = posn[z];
            if (q > j + 1) { m.i = i; m.j = j; m.k = q - 1; }
            else if (q < i) { m.i = q; m.j = i - 1; m.k = j; }
            else return false;
        }
        return true;
    }
    if (r < (uint32_t)P_SWP) {
        int a = rnd(N);
        int maxd = N - 1 - a;
        if (maxd < 2) return false;
        int d = 2 + rnd(1 + rnd(maxd - 1));
        m.type = 1; m.i = a; m.j = a + d;
        return true;
    }
    {
        int a = rnd(N), x = ord_[a];
        int t;
        if (rng() & 1) {
            int y = candP[x * K_ + rnd(K_)];
            t = posn[y] + 1;
        } else {
            int z = candS[x * K_ + rnd(K_)];
            t = posn[z] - 1;
        }
        if (t < 0 || t >= N || t == a) return false;
        int u = min(a, t), v = max(a, t);
        if (v - u == 1) { m.type = 0; m.i = u; m.j = u; m.k = v; }
        else { m.type = 1; m.i = u; m.j = v; }
        return true;
    }
}

static inline double log1pFast(double x) {
    if (fabs(x) < 0.004) {
        double x2 = x * x;
        return x - 0.5 * x2 + x2 * x * (1.0 / 3.0) - x2 * x2 * 0.25;
    }
    return log1p(x);
}

static const int LNB = 14;
static double lnTab[1 << LNB];

struct Params {
    double T0, T1, lam0, lam1, wG, wE;
};

static inline double deltaF(const Mv& m, const Params& P, double lam, double& dTrue) {
    double qg = (double)(Qt + curG + 1);
    double lg = log1pFast((double)m.dG / qg);
    double cc = (double)m.dC * invB;
    double ee = 2e-6 * (double)m.dE;
    dTrue = lg - cc - ee;
    double dF = P.wG * lg - cc - P.wE * ee;
    if (lam > 0) {
        ll nc = curCost + m.dC;
        ll v1 = nc > B ? nc - B : 0, v0 = curCost > B ? curCost - B : 0;
        dF -= lam * invB * (double)(v1 - v0);
    }
    return dF;
}

static double calibrate(const Params& P, int want) {
    double sum = 0;
    int cnt = 0;
    Mv m;
    for (int tries = 0; tries < want * 20 && cnt < want; tries++) {
        if (!genMove(m)) continue;
        evalMove(m);
        double dt;
        double d = deltaF(m, P, P.lam0, dt);
        if (!validMove(m)) continue;
        if (d == 0) continue;
        sum += fabs(d);
        cnt++;
    }
    return cnt ? sum / cnt : 1e-3;
}


static void anneal(double tEnd, const Params& P, bool stopWhenFeasible) {
    double tS = nowSec();
    double span = max(1e-9, tEnd - tS);
    double T = P.T0, lam = P.lam0;
    Mv m;
    ll acc = 0;
    for (ll it = 0;; ++it) {
        if (!(it & 127)) {
            double t = nowSec();
            if (t >= tEnd) break;
            double pr = (t - tS) / span;
            T = P.T0 * pow(P.T1 / P.T0, pr);
            lam = (P.lam0 > 0) ? P.lam0 * pow(P.lam1 / P.lam0, pr) : 0;
        }
        if (!genMove(m)) continue;
        evalMove(m);
        double dTrue;
        double dF = deltaF(m, P, lam, dTrue);
        if (dF < T * lnTab[rng() & ((1 << LNB) - 1)]) continue;
        if (!validMove(m)) continue;
        applyMove(m);
        curCost += m.dC; curG += m.dG; curE += m.dE; curRaw += dTrue;
        ++acc;
        if (curCost <= B) {
            saveBestIfBetter();
            if (stopWhenFeasible) break;
        }
    }
    rebuild();
}

// first-improvement descent under hard budget; returns when no move improves
static bool tryImprove(Mv& m, double eps) {
    evalMove(m);
    if (curCost + m.dC > B) return false;
    double qg = (double)(Qt + curG + 1);
    double dT = log1pFast((double)m.dG / qg) - (double)m.dC * invB - 2e-6 * (double)m.dE;
    if (dT <= eps) return false;
    if (!validMove(m)) return false;
    applyMove(m);
    curCost += m.dC; curG += m.dG; curE += m.dE; curRaw += dT;
    return true;
}

static void descent(double tEnd) {
    memcpy(ord_, bestOrd, sizeof(int) * N);
    rebuild();
    bool improved = true;
    Mv m;
    int pass = 0;
    while (improved && nowSec() < tEnd) {
        improved = false;
        ++pass;
        // insertions
        for (int a = 0; a < N; a++) {
            int x = ord_[a];
            int wl = lo_[x], wr = hi_[x];
            for (int e = pOff[x]; e < pOff[x + 1]; e++) wl = max(wl, posn[pAdj[e]] + 1);
            for (int e = sOff[x]; e < sOff[x + 1]; e++) wr = min(wr, posn[sAdj[e]] - 1);
            for (int b = wl; b <= wr; b++) {
                if (b == a) continue;
                setInsert(m, a, b);
                if (tryImprove(m, 1e-12)) { improved = true; break; }
            }
            if ((a & 31) == 0 && nowSec() >= tEnd) break;
        }
        // swaps
        for (int a = 0; a < N; a++) {
            for (int b = a + 2; b < N; b++) {
                m.type = 1; m.i = a; m.j = b;
                if (tryImprove(m, 1e-12)) improved = true;
            }
            if ((a & 31) == 0 && nowSec() >= tEnd) break;
        }
        // blocks of length 2..4 exchanged with following block of any length
        for (int lenA = 2; lenA <= 4; lenA++) {
            for (int i = 0; i + lenA < N; i++) {
                int j = i + lenA - 1;
                for (int k = j + 1; k < N; k++) {
                    m.type = 0; m.i = i; m.j = j; m.k = k;
                    if (tryImprove(m, 1e-12)) { improved = true; break; }
                }
            }
            if (nowSec() >= tEnd) break;
        }
        // reversed roles: single/short block B moved before long A
        for (int lenB = 1; lenB <= 3; lenB++) {
            for (int k = lenB; k < N; k++) {
                int j = k - lenB;
                for (int i = j; i >= 0; i--) {
                    m.type = 0; m.i = i; m.j = j; m.k = k;
                    if (tryImprove(m, 1e-12)) { improved = true; break; }
                }
            }
            if (nowSec() >= tEnd) break;
        }
    }
    saveBestIfBetter();
}

// brute force for tiny N
static double bfBest;
static int bfOrd[16], bfBestOrd[16];
static bool bfFound;
static int predMask[16];
static void bfDfs(int k, int used, ll cost, ll sumO, ll g, ll e, int last) {
    if (k == N) {
        double val = (double)(Qt + g) * exp(-(double)cost * invB - 2e-6 * (double)e);
        if (!bfFound || val > bfBest) {
            bfFound = true;
            bfBest = val;
            memcpy(bfBestOrd, bfOrd, sizeof(int) * N);
        }
        return;
    }
    for (int v = 0; v < N; v++) {
        if (used >> v & 1) continue;
        if (k < lo_[v] || k > hi_[v]) continue;
        if ((predMask[v] & used) != predMask[v]) continue;
        ll c = cost + pin_[v] * (L0 + sumO) + pout_[v] * O[v];
        if (c > B) continue;
        ll g2 = g, e2 = e;
        if (last >= 0) {
            int w = W[last * N + v];
            g2 += w >> SH;
            e2 += w & ((1 << SH) - 1);
        }
        bfOrd[k] = v;
        bfDfs(k + 1, used | (1 << v), c, sumO + O[v], g2, e2, v);
    }
}

// ---------------------------------------------------------------- input
static vector<char> inbuf;
static size_t ip_ = 0;
static inline void skipWS() {
    while (ip_ < inbuf.size() && (unsigned char)inbuf[ip_] <= ' ') ip_++;
}
static ll readInt() {
    skipWS();
    bool neg = false;
    if (ip_ < inbuf.size() && inbuf[ip_] == '-') { neg = true; ip_++; }
    ll v = 0;
    while (ip_ < inbuf.size() && inbuf[ip_] >= '0' && inbuf[ip_] <= '9') v = v * 10 + (inbuf[ip_++] - '0');
    return neg ? -v : v;
}
static ll readMilli() {
    skipWS();
    ll a = 0, f = 0;
    int fd = 0;
    while (ip_ < inbuf.size() && inbuf[ip_] >= '0' && inbuf[ip_] <= '9') a = a * 10 + (inbuf[ip_++] - '0');
    if (ip_ < inbuf.size() && inbuf[ip_] == '.') {
        ip_++;
        while (ip_ < inbuf.size() && inbuf[ip_] >= '0' && inbuf[ip_] <= '9') {
            if (fd < 3) { f = f * 10 + (inbuf[ip_] - '0'); fd++; }
            ip_++;
        }
    }
    while (fd < 3) { f *= 10; fd++; }
    return a * 1000 + f;
}

int main() {
    T_START = chrono::steady_clock::now();
    {
        size_t cap = 1 << 22, len = 0;
        inbuf.resize(cap);
        while (true) {
            size_t r = fread(inbuf.data() + len, 1, cap - len, stdin);
            len += r;
            if (len < cap) break;
            cap *= 2;
            inbuf.resize(cap);
        }
        inbuf.resize(len);
    }
    N = (int)readInt();
    L0 = readInt();
    B = readInt();
    Qt = 0;
    constPout = 0;
    for (int i = 0; i < N; i++) {
        Qt += readMilli();
        O[i] = readInt();
        pin_[i] = readInt();
        pout_[i] = readInt();
        constPout += pout_[i] * O[i];
    }
    for (int i = 0; i < N; i++)
        for (int j = 0; j < N; j++) W[i * N + j] = (int)(readMilli() << SH);
    for (int i = 0; i < N; i++)
        for (int j = 0; j < N; j++) W[i * N + j] |= (int)readMilli();
    int M = (int)readInt();
    vector<pair<int, int>> edges(M);
    vector<int> sdeg(N + 1, 0), pdeg(N + 1, 0);
    for (int e = 0; e < M; e++) {
        int u = (int)readInt() - 1, v = (int)readInt() - 1;
        edges[e] = {u, v};
        sdeg[u]++;
        pdeg[v]++;
    }
    for (int i = 0; i < N; i++) {
        lo_[i] = (int)readInt() - 1;
        hi_[i] = (int)readInt() - 1;
    }
    invB = 1.0 / (double)B;
    // CSR
    sOff[0] = pOff[0] = 0;
    for (int i = 0; i < N; i++) {
        sOff[i + 1] = sOff[i] + sdeg[i];
        pOff[i + 1] = pOff[i] + pdeg[i];
    }
    sAdj.assign(max(1, M), 0);
    pAdj.assign(max(1, M), 0);
    {
        vector<int> sp(sOff, sOff + N), pp(pOff, pOff + N);
        for (auto& e : edges) {
            sAdj[sp[e.first]++] = e.second;
            pAdj[pp[e.second]++] = e.first;
        }
    }
    // tighten intervals through precedence
    vector<int> topo;
    {
        vector<int> indeg(N);
        for (int i = 0; i < N; i++) indeg[i] = pdeg[i];
        vector<int> q;
        for (int i = 0; i < N; i++) if (!indeg[i]) q.push_back(i);
        for (size_t h = 0; h < q.size(); h++) {
            int u = q[h];
            topo.push_back(u);
            for (int e = sOff[u]; e < sOff[u + 1]; e++)
                if (--indeg[sAdj[e]] == 0) q.push_back(sAdj[e]);
        }
        vector<bitset<MAXN>> anc(N), desc(N);
        for (int v : topo)
            for (int e = pOff[v]; e < pOff[v + 1]; e++) {
                int u = pAdj[e];
                anc[v] |= anc[u];
                anc[v].set(u);
            }
        for (int h = (int)topo.size() - 1; h >= 0; h--) {
            int v = topo[h];
            for (int e = sOff[v]; e < sOff[v + 1]; e++) {
                int w = sAdj[e];
                desc[v] |= desc[w];
                desc[v].set(w);
            }
        }
        for (int v = 0; v < N; v++) {
            lo_[v] = max(lo_[v], (int)anc[v].count());
            hi_[v] = min(hi_[v], N - 1 - (int)desc[v].count());
        }
        for (int v : topo)
            for (int e = pOff[v]; e < pOff[v + 1]; e++) lo_[v] = max(lo_[v], lo_[pAdj[e]] + 1);
        for (int h = (int)topo.size() - 1; h >= 0; h--) {
            int v = topo[h];
            for (int e = sOff[v]; e < sOff[v + 1]; e++) hi_[v] = min(hi_[v], hi_[sAdj[e]] - 1);
        }
    }

    // tiny instances: exact search
    if (N <= 10) {
        for (int v = 0; v < N; v++) {
            predMask[v] = 0;
            for (int e = pOff[v]; e < pOff[v + 1]; e++) predMask[v] |= 1 << pAdj[e];
        }
        bfFound = false;
        bfDfs(0, 0, 0, 0, 0, 0, -1);
        if (!bfFound) {
            for (int i = 0; i < N; i++) bfBestOrd[i] = topo[i];
        }
        for (int i = 0; i < N; i++) printf("%d%c", bfBestOrd[i] + 1, i + 1 < N ? ' ' : '\n');
        return 0;
    }

    //candidate lists
    K_ = min(KC, N - 1);
    {
        double Qest = (double)Qt / 1000.0 + 60.0 * (N - 1);
        vector<pair<double, int>> tmp;
        auto val = [&](int i, int j) {
            int w = W[i * N + j];
            return (double)(w >> SH) * 1e-3 / Qest - 2e-3 * (double)(w & ((1 << SH) - 1)) * 1e-3;
        };
        for (int x = 0; x < N; x++) {
            tmp.clear();
            for (int y = 0; y < N; y++) if (y != x) tmp.push_back({-val(y, x), y});
            partial_sort(tmp.begin(), tmp.begin() + K_, tmp.end());
            for (int t = 0; t < K_; t++) candP[x * K_ + t] = tmp[t].second;
            tmp.clear();
            for (int y = 0; y < N; y++) if (y != x) tmp.push_back({-val(x, y), y});
            partial_sort(tmp.begin(), tmp.begin() + K_, tmp.end());
            for (int t = 0; t < K_; t++) candS[x * K_ + t] = tmp[t].second;
        }
    }
    for (int i = 0; i < (1 << LNB); i++) lnTab[i] = log((i + 0.5) / (double)(1 << LNB));

    //initial feasible order: EDF on tightened windows
    {
        vector<int> rem(N);
        for (int i = 0; i < N; i++) rem[i] = pdeg[i];
        vector<char> done(N, 0);
        for (int t = 0; t < N; t++) {
            int best = -1;
            for (int pass = 0; pass < 2 && best < 0; pass++)
                for (int i = 0; i < N; i++) {
                    if (done[i] || rem[i] != 0) continue;
                    if (pass == 0 && lo_[i] > t) continue;
                    if (best < 0 || hi_[i] < hi_[best] ||
                        (hi_[i] == hi_[best] && O[i] * pin_[best] < O[best] * pin_[i]))
                        best = i;
                }
            ord_[t] = best;
            done[best] = 1;
            for (int e = sOff[best]; e < sOff[best + 1]; e++) rem[sAdj[e]]--;
        }
    }
    rebuild();
    saveBestIfBetter();

    const double TL = TL_SEC;
    double reserve = 0.02 + N * 0.0001;
    double tSAend = TL - reserve;

    P_INS = (int)envd("P_INS", P_INS); P_GINS = (int)envd("P_GINS", P_GINS);
    P_BLK = (int)envd("P_BLK", P_BLK); P_GBLK = (int)envd("P_GBLK", P_GBLK);
    P_SWP = (int)envd("P_SWP", P_SWP);

    // phase 0: reach budget feasibility via cost-only annealing
    static int minCostOrd[MAXN];
    ll minCost = LLONG_MAX;
    if (!haveBest) {
        Params p0{0, 0, 0, 0, 0.0, 0.0};
        double avg = calibrate(p0, 3000);
        int attempt = 0;
        while (!haveBest && nowSec() < tSAend) {
            double left = tSAend - nowSec();
            double slice = (attempt == 0) ? 0.5 * left : 0.5 * left + 0.02;
            p0.T0 = avg * (attempt == 0 ? envd("C0M", 1.0) : 0.3);
            p0.T1 = avg * envd("C1M", 0.0003);
            anneal(min(tSAend, nowSec() + slice), p0, true);
            if (!haveBest) {
                if (curCost < minCost) {
                    minCost = curCost;
                    memcpy(minCostOrd, ord_, sizeof(int) * N);
                }
            }
            attempt++;
        }
        if (haveBest) {
            memcpy(ord_, bestOrd, sizeof(int) * N);
            rebuild();
        } else {
            // budget not reached: output the cheapest order seen and stop
            for (int i = 0; i < N; i++) printf("%d%c", minCostOrd[i] + 1, i + 1 < N ? ' ' : '\n');
            return 0;
        }
    }


    // main annealing rounds
    Params pm{0, 0, 0, 0, 1.0, 1.0};
    pm.lam0 = envd("LAM0", 30.0);
    pm.lam1 = envd("LAM1", 300.0);
    double c0 = envd("C0", 0.4), c1 = envd("C1", 0.05);
    int R = (N <= 40) ? 6 : (N <= 120) ? 3 : (N <= 250) ? 2 : 1;
    R = (int)envd("ROUNDS", R);
    double tMainStart = nowSec();
    double roundLen = (tSAend - tMainStart) / R;
    for (int r = 0; r < R; r++) {
        if (haveBest && r > 0) {
            memcpy(ord_, bestOrd, sizeof(int) * N);
            rebuild();
        }
        double avg = calibrate(pm, 3000);
        Params pr = pm;
        pr.T0 = avg * c0 * (r == 0 ? 1.0 : 0.5);
        pr.T1 = avg * c1 * 0.1;
        double endR = tMainStart + roundLen * (r + 1);
        anneal(endR, pr, false);
    }

    if (!haveBest) {
        // could not certify budget feasibility: fall back to current order
        memcpy(bestOrd, ord_, sizeof(int) * N);
    }
    descent(TL - 0.01);

    for (int i = 0; i < N; i++) printf("%d%c", bestOrd[i] + 1, i + 1 < N ? ' ' : '\n');
    return 0;
}