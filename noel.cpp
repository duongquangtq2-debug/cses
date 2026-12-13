#include <iostream>
#include <string>
#include <sstream>
#include <cctype>
#include <thread>
#include <chrono>
#include <cstdlib>
#include <ctime>
#include <vector>

using namespace std;

const string RESET = "\033[0m";
const string BOLD = "\033[1m";
const string LA_XANH_DAM = "\033[32m";
const string LA_XANH_SANG = "\033[92m";
const string VANG_SAO = "\033[1;93m"; // Vàng đậm sáng (Ngôi sao & Chữ hoa)
const string NAU_THAN = "\033[33m";
const string TUYET_TRANG = "\033[97m";

vector<string> mauDen = {
    "\033[1;91m", // Đỏ
    "\033[1;93m", // Vàng
    "\033[1;96m", // Xanh lơ
    "\033[1;95m"  // Hồng/Tím
};

string chuanHoaTen(string s)
{
    stringstream ss(s);
    string word, res = "";
    while (ss >> word)
    {
        word[0] = toupper(word[0]);
        for (int i = 1; i < word.length(); i++)
            word[i] = tolower(word[i]);
        if (!res.empty())
            res += " ";
        res += word;
    }
    return res;
}

void veKhungHinh(const string &name, int khungRong, const vector<string> &tuyet, int frame, int soDongHienThi)
{
    int n = name.length();
    int maxWidth = n + 2;

    // Dòng 0: Ngôi sao đỉnh cây
    int starSpace = (khungRong - 2) / 2;
    for (int c = 0; c < khungRong; c++)
    {
        if (c == starSpace)
        {
            cout << VANG_SAO << "⭐" << RESET;
            c++;
        }
        else
        {
            cout << TUYET_TRANG << tuyet[0][c] << RESET;
        }
    }
    cout << "\n";

    // Dòng 1 -> n: Tán cây xanh chủ đạo + Điểm đèn tĩnh rải đều
    for (int i = 1; i <= n; i++)
    {
        if (i > soDongHienThi)
        {
            cout << "\n";
            continue;
        }

        int doRongDong = i + 2;
        int leTrai = (khungRong - doRongDong) / 2;
        int lePhai = leTrai + doRongDong;

        for (int c = 0; c < khungRong; c++)
        {
            if (c < leTrai || c >= lePhai)
            {
                cout << TUYET_TRANG << tuyet[i][c] << RESET;
            }
            else if (c == leTrai || c == lePhai - 1)
            {
                cout << LA_XANH_DAM << "*" << RESET;
            }
            else
            {
                int j = c - leTrai - 1;
                char kyTu = name[j];

                if (kyTu == ' ')
                {
                    cout << " ";
                }
                // Chữ cái viết hoa đầu từ nổi bật như quả châu vàng
                else if (isupper(kyTu))
                {
                    cout << VANG_SAO << kyTu << RESET;
                }
                // Điểm đèn rải đều tự nhiên (cố định vị trí, chỉ đổi màu nhẹ theo chu kỳ)
                else if ((i * 7 + j * 13) % 9 == 0)
                {
                    int mauIdx = (i + j + frame / 3) % mauDen.size();
                    cout << mauDen[mauIdx] << kyTu << RESET;
                }
                // Phần lớn tán cây giữ màu xanh lá tự nhiên
                else
                {
                    string mauLa = ((i * 3 + j) % 3 == 0) ? LA_XANH_SANG : LA_XANH_DAM;
                    cout << mauLa << kyTu << RESET;
                }
            }
        }
        cout << "\n";
    }

    // Thân cây
    for (int k = 0; k < 3; k++)
    {
        int row = n + 1 + k;
        if (row > soDongHienThi)
        {
            cout << "\n";
            continue;
        }

        int leTrai = (khungRong - 5) / 2;
        for (int c = 0; c < khungRong; c++)
        {
            if (c == leTrai)
            {
                cout << NAU_THAN << "[@@@]" << RESET;
                c += 4;
            }
            else
            {
                cout << TUYET_TRANG << tuyet[row][c] << RESET;
            }
        }
        cout << "\n";
    }

    // Thảm tuyết dưới gốc
    if (soDongHienThi >= n + 4)
    {
        int rongNen = min(khungRong - 4, max(11, maxWidth + 4));
        int leNen = (khungRong - rongNen) / 2;
        for (int c = 0; c < khungRong; c++)
        {
            if (c >= leNen && c < leNen + rongNen)
                cout << TUYET_TRANG << BOLD << "~" << RESET;
            else
                cout << " ";
        }
        cout << "\n";
    }
}

void capNhatTuyet(vector<string> &tuyet, int tongDong, int khungRong)
{
    for (int r = tongDong - 1; r > 0; r--)
        tuyet[r] = tuyet[r - 1];

    for (int c = 0; c < khungRong; c++)
    {
        int r = rand() % 45;
        if (r == 0)
            tuyet[0][c] = '*';
        else if (r == 1)
            tuyet[0][c] = '.';
        else
            tuyet[0][c] = ' ';
    }
}

int main()
{
    srand(time(0));

    string rawName;
    cout << "Nhap ten cua ban: ";
    getline(cin, rawName);

    string name = chuanHoaTen(rawName);
    int n = name.length();
    if (n == 0)
        return 0;

    int maxWidth = n + 2;
    int khungRong = maxWidth + 24;
    int tongDong = n + 5;

    vector<string> tuyet(tongDong, string(khungRong, ' '));

    cout << "\033[2J\033[?25l";

    for (int buoc = 0; buoc <= tongDong; buoc++)
    {
        capNhatTuyet(tuyet, tongDong, khungRong);
        cout << "\033[H";
        veKhungHinh(name, khungRong, tuyet, 0, buoc);
        this_thread::sleep_for(chrono::milliseconds(100));
    }

    int frame = 0;
    while (true)
    {
        capNhatTuyet(tuyet, tongDong, khungRong);
        cout << "\033[H";
        veKhungHinh(name, khungRong, tuyet, frame, tongDong);
        frame++;
        this_thread::sleep_for(chrono::milliseconds(250));
    }

    return 0;
}