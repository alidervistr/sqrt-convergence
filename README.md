# SqrtConvergence

A lightweight, bilingual (Turkish / English) C++ command-line benchmark that tests how many consecutive square root iterations a positive number takes to converge to `1.0` under IEEE 754 floating-point precision limits, comparing real CPU execution against the theoretical logarithmic bound.

Pozitif bir sayının arka arkaya karekökü alındığında IEEE 754 kayan nokta (floating-point) hassasiyet sınırları nedeniyle kaç adımda `1.0` değerine yuvarlandığını ölçen ve işlemcinin gerçek adım sayısını teorik logaritmik formülle karşılaştıran hafif, iki dilli C++ konsol aracı.

---

## Mathematical Formula / Matematiksel Formül

In pure mathematics, $x^{2^{-n}}$ only approaches $1$ as $n \to \infty$. On real hardware with rounding tolerance $\delta$, the number of steps $n$ required to reach $1$ is:

$$n = \left\lceil \log_2 \left( \frac{\vert{}\ln(x)\vert{}}{\ln(1 + \delta)} \right) \right\rceil$$

---

## Features / Özellikler

- **Bilingual CLI:** Interactive language selection (`Türkçe` / `English`) on startup.
- **Hardware vs. Theory Comparison:** Tests `float` (32-bit), `double` (64-bit), and `long double` (80-bit) side by side using `<limits>`.
- **Zero External Dependencies:** Built purely with standard C++ libraries.
- **Edge-Case Safe:** Handles overflow (`INF`), underflow (`0`), comma decimals (`3,14`), and invalid text inputs gracefully.

---

## Build from Source / Kaynak Koddan Derleme

To compile a standalone Windows executable with static runtime libraries:

```bash
g++ -O2 -static -static-libgcc -static-libstdc++ SqrtConvergence.cpp -o SqrtConvergence.exe