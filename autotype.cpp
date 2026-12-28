#include <iostream>
#include <string>
#include <cstdlib>
#include <thread>
#include <chrono>
#include <random>

using namespace std;

string noiDung = R"(Hi guys! We’re having a small picnic this weekend to celebrate the end of our exams, and I can’t wait to relax together. We’re going to play some fun board games, listen to music, and eat snacks. Meet at the Central Park main gate this Sunday, May 10th, at 3:00 PM. Don’t forget to wear comfortable clothes! Bring your favorite drinks and lots of energy. See you all there, and please let me know if you can make it!)";

void goMotKyTu(char c)
{
    string cmd;
    if (c == '\n')
    {
        cmd = "osascript -e 'tell application \"System Events\" to key code 36'";
    }
    else if (c == '\\')
    {
        cmd = "osascript -e 'tell application \"System Events\" to keystroke \"\\\\\"'";
    }
    else if (c == '"')
    {
        cmd = "osascript -e 'tell application \"System Events\" to keystroke \"\\\"\"'";
    }
    else
    {
        cmd = "osascript -e 'tell application \"System Events\" to keystroke \"";
        cmd += c;
        cmd += "\"'";
    }
    system(cmd.c_str());
}

void demNguoc(int giay)
{
    for (int i = giay; i > 0; i--)
    {
        cout << "Bat dau go sau " << i << " giay...\n";
        this_thread::sleep_for(chrono::seconds(1));
    }
}

int main()
{
    cout << "Hay click chuot vao o can go ngay sau khi Enter!\n";
    cout << "Nhan Enter de bat dau dem nguoc 5 giay...";
    cin.get();

    demNguoc(5);

    random_device rd;
    mt19937 gen(rd());
    // Đã giảm 3 lần thời gian delay (tốc độ x3)
    uniform_int_distribution<> distPhim(13, 40);
    uniform_int_distribution<> distDauCau(50, 100);

    for (char c : noiDung)
    {
        goMotKyTu(c);
        if (c == '.' || c == ',' || c == '\n')
        {
            this_thread::sleep_for(chrono::milliseconds(distDauCau(gen)));
        }
        else
        {
            this_thread::sleep_for(chrono::milliseconds(distPhim(gen)));
        }
    }

    cout << "\nDa go xong!\n";
    return 0;
}