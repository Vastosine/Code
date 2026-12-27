#include "../init.cpp"

int main() {
    szt n;
    cin >> n;
    szt ans = 0;
    for (szt i = 1; i <= n; i++) {
        ans += n / i * i * i;
    }
    cout << ans << "\n";
    return 0;
}