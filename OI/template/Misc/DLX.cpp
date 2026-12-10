#include "../init.cpp"

class DLX {
  public:
    DLX(szt n, szt m) : first(n + 1) {
        assign(m + 1, L, R, U, D, row, col, siz);
        for (szt i = 0; i <= m; i++) {
            U[i] = D[i] = i;
            L[i] = (i + m) % (m + 1), R[i] = (i + 1) % (m + 1);
        }
    }

    template<typename T>
    DLX(szt n, szt m, T &&a, bool index_1 = false) : DLX(n, m) {
        for (szt i = 1; i <= n; i++) {
            for (szt j = 1; j <= m; j++) {
                if (a[i - !index_1][j - !index_1]) insert(i, j);
            }
        }
    }

    void insert(szt r, szt c) {
        szt cur = newNode();
        row[cur] = r, col[cur] = c, siz[c]++;
        D[U[cur] = c] = U[D[cur] = D[c]] = cur;
        if (!first[r]) first[r] = L[cur] = R[cur] = cur;
        else {
            R[L[cur] = first[r]] = L[R[cur] = R[first[r]]] =cur;
        }
    }

    void remove(szt c) {
        L[R[c]] = L[c], R[L[c]] = R[c];
        for (szt r = D[c]; r != c; r = D[r]) {
            for (szt x = R[r]; x != r; x = R[x]) {
                U[D[x]] = U[x], D[U[x]] = D[x];
                siz[col[x]]--;
            }
        }
    }

    void recover(szt c) {
        L[R[c]] = c, R[L[c]] = c;
        for (szt r = U[c]; r != c; r = U[r]) {
            for (szt x = L[r]; x != r; x = L[x]) {
                U[D[x]] = x, D[U[x]] = x;
                siz[col[x]]++;
            }
        }
    }

    pair<bool, vst> dance() {
        return {__dance(), ans};
    }

    void removeRow(szt r) {
        szt st = first[r];
        remove(col[st]);
        for (szt j = R[st]; j != st; j = R[j]) remove(col[j]);
    }
  private:
    bool __dance() {
        if (!R[0]) return true;
        szt c = R[0];
        for (szt i = c; i; i = R[i]) if (siz[i] < siz[c]) c = i;
        remove(c);
        for (szt i = D[c]; i != c; i = D[i]) {
            ans.push_back(row[i]);
            for (szt j = R[i]; j != i; j = R[j]) remove(col[j]);
            if (__dance()) return true;
            for (szt j = L[i]; j != i; j = L[j]) recover(col[j]);
            ans.pop_back();
        }
        recover(c);
        return false;
    }

    szt newNode() {
        for (vst *p : {&L, &R, &U, &D, &row, &col}) {
            p->push_back(0);
        }
        return L.size() - 1;
    }
    
    vst L, R, U, D, row, col, siz, first, ans;
};

int main() {
    szt n, m;
    cin >> n >> m;
    vector<vst> a(n, vst(m));
    cin >> a;
    auto [u, v] = DLX(n, m, a).dance();
    if (u) cout << v;
    else cout << "No Solution!";
}