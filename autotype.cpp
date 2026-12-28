#include <iostream>
#include <string>
#include <cstdlib>
#include <thread>
#include <chrono>
#include <random>

using namespace std;

string noiDung = R"(Hi guys! We can't wait to invite you to our Robotics Project Demo to celebrate the completion of our eight-week student project. The event is on Friday, 20 November, at 3:00 p.m. We're meeting at 2:45 p.m. at the Innovation Center entrance so we can walk in together. There'll be a live robot demonstration and a short design talk. Then it's time for visitors to try the simple controls! Please bring your student card and a notebook. We'll also upload photos after the event, so you won't miss anything. It'll be really exciting! See you there!)";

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
    // Tăng tốc độ x5 (tức x15 so với ban đầu)
    uniform_int_distribution<> distPhim(3, 8);
    uniform_int_distribution<> distDauCau(10, 20);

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