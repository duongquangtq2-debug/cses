#include <iostream>
#include <string>
#include <cstdlib>
#include <thread>
#include <chrono>
#include <random>

using namespace std;

string noiDung = R"(Our technical campus is located east of the city centre. The campus is modern and safe, and visitors enter at the west gate beside the Library.

There are many great facilities here. For example, in the north, you can find the Computer Lab with 60 computers and the Robotics & Electronics Space for student demonstrations.

In the centre is the Innovation Center, which has project rooms and student displays. Beside it, there is a Student Project Area open until 8:00 p.m.

In the south, you can see the Mechanical Workshop. It is a large, noisy practical area, and it is much noisier than the Library, which offers quiet study space and 20 group tables.

In my opinion, the most useful place is the Library because students can study quietly and work together at the group tables.)";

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
    uniform_int_distribution<> distPhim(40, 120);
    uniform_int_distribution<> distDauCau(150, 300);Visible Buildings Queries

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