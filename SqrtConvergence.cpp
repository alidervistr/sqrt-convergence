#include <iostream>
#include <cmath>
#include <limits>
#include <iomanip>
#include <string>
#include <sstream>
#include <algorithm>
#include <cctype>

#ifdef _WIN32
#include <windows.h>
#endif

enum class Lang { TR, EN };

// Windows terminalinde Türkçe karakterleri bozulmadan UTF-8 olarak okur
std::string readLineUtf8() {
#ifdef _WIN32
    HANDLE hIn = GetStdHandle(STD_INPUT_HANDLE);
    DWORD mode = 0;
    if (GetConsoleMode(hIn, &mode)) {
        wchar_t buffer[512];
        DWORD readCount = 0;
        if (ReadConsoleW(hIn, buffer, 511, &readCount, nullptr)) {
            int utf8Len = WideCharToMultiByte(
                CP_UTF8, 0, buffer, static_cast<int>(readCount),
                nullptr, 0, nullptr, nullptr
            );
            if (utf8Len > 0) {
                std::string result(utf8Len, '\0');
                WideCharToMultiByte(
                    CP_UTF8, 0, buffer, static_cast<int>(readCount),
                    &result[0], utf8Len, nullptr, nullptr
                );
                return result;
            }
            return "";
        }
    }
#endif
    std::string line;
    if (!std::getline(std::cin, line)) return "exit";
    return line;
}

std::string trim(const std::string& s) {
    size_t start = s.find_first_not_of(" \t\r\n");
    if (start == std::string::npos) return "";
    size_t end = s.find_last_not_of(" \t\r\n");
    return s.substr(start, end - start + 1);
}

void replaceAll(std::string& str, const std::string& from, const std::string& to) {
    size_t pos = 0;
    while ((pos = str.find(from, pos)) != std::string::npos) {
        str.replace(pos, from.length(), to);
        pos += to.length();
    }
}

// Türkçe karakterleri ve büyük harfleri tek formata indirger (örn: "Türkçe" -> "turkce")
std::string normalizeInput(std::string s) {
    s = trim(s);
    replaceAll(s, "\xC3\x87", "c"); // Ç
    replaceAll(s, "\xC3\xA7", "c"); // ç
    replaceAll(s, "\xC4\x9E", "g"); // Ğ
    replaceAll(s, "\xC4\x9F", "g"); // ğ
    replaceAll(s, "\xC4\xB0", "i"); // İ
    replaceAll(s, "\xC4\xB1", "i"); // ı
    replaceAll(s, "\xC3\x96", "o"); // Ö
    replaceAll(s, "\xC3\xB6", "o"); // ö
    replaceAll(s, "\xC5\x9E", "s"); // Ş
    replaceAll(s, "\xC5\x9F", "s"); // ş
    replaceAll(s, "\xC3\x9C", "u"); // Ü
    replaceAll(s, "\xC3\xBC", "u"); // ü

    for (char& c : s) {
        c = static_cast<char>(std::tolower(static_cast<unsigned char>(c)));
    }
    return s;
}

// Tablo hizalamasının UTF-8 Türkçe karakterlerde kaymaması için yardımcı fonksiyonlar
size_t utf8Length(const std::string& s) {
    size_t len = 0;
    for (unsigned char c : s) {
        if ((c & 0xC0) != 0x80) len++;
    }
    return len;
}

std::string padRight(const std::string& s, size_t width) {
    size_t len = utf8Length(s);
    if (len >= width) return s;
    return s + std::string(width - len, ' ');
}

template <typename T>
std::string bitEtiketi() {
    if (std::numeric_limits<T>::digits == 24) return "32-bit";
    if (std::numeric_limits<T>::digits == 53) return "64-bit";
    if (std::numeric_limits<T>::digits == 64) return "80-bit";
    return std::to_string(sizeof(T) * 8) + "-bit";
}

template <typename T>
int teorikAdimHesapla(long double x) {
    if (x == 1.0L) return 0;

    T eps = std::numeric_limits<T>::epsilon();
    long double delta = (x > 1.0L) ? (static_cast<long double>(eps) / 2.0L)
                                   : (static_cast<long double>(eps) / 4.0L);

    long double pay = std::abs(std::log(x));
    long double payda = std::log1p(delta);

    if (pay <= payda) return 0;
    return static_cast<int>(std::ceil(std::log2(pay / payda)));
}

template <typename T>
int donanimAdimTesti(long double baslangicSayisi) {
    T deger = static_cast<T>(baslangicSayisi);

    if (std::isinf(deger)) return -1;               // Overflow (Üst Taşma)
    if (deger == static_cast<T>(0.0)) return -2;    // Underflow (Sıfırlanma)

    int adim = 0;
    while (deger != static_cast<T>(1.0)) {
        deger = std::sqrt(deger);
        adim++;
        if (adim > 100000) return -3;               // Güvenlik sınırı
    }
    return adim;
}

template <typename T>
void satirYazdir(const std::string& tipAdi, long double x, Lang lang) {
    int teorik = teorikAdimHesapla<T>(x);
    int gercek = donanimAdimTesti<T>(x);
    T eps = std::numeric_limits<T>::epsilon();

    std::ostringstream oss;
    oss << std::scientific << std::setprecision(2) << eps;

    std::string gercekStr;
    if (gercek == -1) {
        gercekStr = (lang == Lang::TR) ? "Taşma (INF)" : "Overflow (INF)";
    } else if (gercek == -2) {
        gercekStr = (lang == Lang::TR) ? "Sıfırlandı" : "Underflow (0)";
    } else if (gercek == -3) {
        gercekStr = (lang == Lang::TR) ? "Limit Aşıldı" : "Limit Exceeded";
    } else {
        gercekStr = std::to_string(gercek);
    }

    std::cout << "| " << padRight(tipAdi, 13)
              << "| " << padRight(bitEtiketi<T>(), 8)
              << "| " << padRight(oss.str(), 14)
              << "| " << padRight(std::to_string(teorik), 14)
              << "| " << padRight(gercekStr, 15) << "|\n";
}

Lang dilSec() {
    while (true) {
        std::cout << "Türkçe or English? : ";
        std::string cevap = normalizeInput(readLineUtf8());

        if (cevap == "turkce" || cevap == "tr") {
            return Lang::TR;
        }
        if (cevap == "english" || cevap == "en") {
            return Lang::EN;
        }
        if (cevap == "exit" || cevap == "cikis" || cevap == "0") {
            std::exit(0);
        }

        std::cout << "Geçersiz seçim / Invalid choice. (Türkçe / English)\n\n";
    }
}

void baslikGoster(Lang lang) {
    std::cout << "\n=========================================================================\n";
    if (lang == Lang::TR) {
        std::cout << "         KAYAN NOKTA (FLOATING-POINT) KAREKÖK YAKINSAMA TESTİ            \n";
        std::cout << "=========================================================================\n";
        std::cout << "Bu araç, girdiğiniz pozitif bir sayının arka arkaya karekökünü alarak\n";
        std::cout << "işlemcinizin hassasiyet sınırı nedeniyle kaç adımda 1'e yuvarlandığını\n";
        std::cout << "teorik matematik formülüyle karşılaştırır.\n";
    } else {
        std::cout << "          FLOATING-POINT SQUARE ROOT CONVERGENCE BENCHMARK               \n";
        std::cout << "=========================================================================\n";
        std::cout << "This tool repeatedly takes the square root of a positive number to show\n";
        std::cout << "how many steps it takes for your CPU precision limit to round it to 1,\n";
        std::cout << "comparing actual hardware steps against the theoretical formula.\n";
    }
    std::cout << "-------------------------------------------------------------------------\n\n";
}

bool sayiOku(const std::string& rawInput, long double& outVal) {
    std::string cleaned = trim(rawInput);
    if (cleaned.empty()) return false;

    std::replace(cleaned.begin(), cleaned.end(), ',', '.');
    try {
        size_t pos = 0;
        outVal = std::stold(cleaned, &pos);
        return pos == cleaned.size();
    } catch (...) {
        return false;
    }
}

int main() {
#ifdef _WIN32
    SetConsoleOutputCP(CP_UTF8);
    SetConsoleCP(CP_UTF8);
    SetConsoleTitleW(L"Sqrt Convergence Benchmark");
#endif

    Lang lang = dilSec();
    baslikGoster(lang);

    while (true) {
        if (lang == Lang::TR) {
            std::cout << "Pozitif bir sayı girin (Çıkış için 0 veya çıkış): ";
        } else {
            std::cout << "Enter a positive number (Type 0 or exit to quit): ";
        }

        std::string rawInput = readLineUtf8();
        std::string norm = normalizeInput(rawInput);

        if (norm == "0" || norm == "exit" || norm == "cikis") {
            break;
        }

        long double sayi = 0.0L;
        if (!sayiOku(rawInput, sayi)) {
            if (lang == Lang::TR) {
                std::cout << "[!] Geçersiz giriş. Lütfen sadece sayı girin (örn: 1000000 veya 1e50).\n\n";
            } else {
                std::cout << "[!] Invalid input. Please enter a valid number (e.g. 1000000 or 1e50).\n\n";
            }
            continue;
        }

        if (sayi == 0.0L) {
            break;
        }

        if (sayi < 0.0L || std::isinf(sayi) || std::isnan(sayi)) {
            if (lang == Lang::TR) {
                std::cout << "[!] Lütfen 0'dan büyük sonlu bir pozitif sayı girin.\n\n";
            } else {
                std::cout << "[!] Please enter a finite positive number greater than 0.\n\n";
            }
            continue;
        }

        std::cout << "\n";
        if (lang == Lang::TR) {
            std::cout << "Girilen Değer: " << std::setprecision(10) << sayi << "\n";
            std::cout << "+--------------+---------+---------------+---------------+----------------+\n";
            std::cout << "| Veri Tipi    | Mimari  | Hassasiyet    | Teorik Adım   | Gerçek Adım    |\n";
            std::cout << "+--------------+---------+---------------+---------------+----------------+\n";
        } else {
            std::cout << "Input Value: " << std::setprecision(10) << sayi << "\n";
            std::cout << "+--------------+---------+---------------+---------------+----------------+\n";
            std::cout << "| Data Type    | Arch    | Precision     | Theoretical   | Actual Steps   |\n";
            std::cout << "+--------------+---------+---------------+---------------+----------------+\n";
        }

        satirYazdir<float>("float", sayi, lang);
        satirYazdir<double>("double", sayi, lang);
        satirYazdir<long double>("long double", sayi, lang);

        std::cout << "+--------------+---------+---------------+---------------+----------------+\n";
        if (lang == Lang::TR) {
            std::cout << "Not: 'Teorik Adım' logaritmik denklemden, 'Gerçek Adım' işlemcinin\n";
            std::cout << "     karekök döngüsünden elde edilmiştir.\n\n";
        } else {
            std::cout << "Note: 'Theoretical' comes from the logarithmic formula; 'Actual Steps'\n";
            std::cout << "      comes from running real CPU sqrt() iterations.\n\n";
        }
    }

    return 0;
}