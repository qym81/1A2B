#ifdef _WIN32
#include <cstdlib>
#include <conio.h>
#else
#include <cstdlib>
#include <termios.h>
#include <unistd.h>
#endif

#include <iostream>
#include <random>
#include <array>
#include <algorithm>
#include <fstream>
#include <limits>
#include <string>
#include <cctype>

std::random_device rd;
std::mt19937 gen(rd());
// std::uniform_int_distribution<int>dist(1000, 9999);
const std::string line(36, '=');

namespace Color {
    constexpr const char* Green  = "\033[32m";
    constexpr const char* Yellow = "\033[33m";
    constexpr const char* Bold   = "\033[1m";
    constexpr const char* Reset  = "\033[0m";
}

std::array<int, 4> generateNum()
{
    std::array<int, 10> pool{0, 1, 2, 3, 4, 5, 6, 7, 8, 9};
    std::array<int, 4> res{};

    std::sample(pool.begin() + 1, pool.end(), res.begin(), 1, gen);

    auto it = std::find(pool.begin() + 1, pool.end(), res[0]);
    std::swap(pool[0], *it);

    std::sample(pool.begin() + 1, pool.end(), res.begin() + 1, 3, gen);
    return res;
}
void PrintIntro()
{
    std::cout << Color::Green;
    std::cout << "\n" << line << "\n";
    std::cout << "1A2B CLI (input \"/help\" for help)\n" << line << "\n";
    std::cout << Color::Reset;
}

void PrintHelp()
{
    std::ifstream file("Config/rules.txt");
    if(!file)
    {
        std::cerr << "错误：无法打开文件\"Config/rules.txt\"\n";
        return;
    }

    std::string line;
    while(std::getline(file, line))
    {
        std::cout << line << std::endl;
    }
    file.close();
}

inline void EnterAltScreen()
{
    std::cout << "\033[?1049h" // Enter spare screen
    << "\033[2J\033[H"
    << std::flush;
}

// Leave spare screen
inline void LeaveAltScreen()
{
    std::cout << "\033[?1049l";
}

void WaitForESC()
{
#ifdef _WIN32
    while(_getch() != 27) {} // Loop while NO_ESC
#else
    termios oldt{}, raw{};
    if (tcgetattr(STDIN_FILENO, &oldt) != 0) return;

    raw = oldt;
    raw.c_lflag &= ~(ICANON | ECHO);
    raw.c_cc[VMIN]  = 1;
    raw.c_cc[VTIME] = 0;
    tcsetattr(STDIN_FILENO, TCSANOW, &raw);

    char c;
    while (read(STDIN_FILENO, &c, 1) == 1 && c != 27) { }

    tcsetattr(STDIN_FILENO, TCSANOW, &oldt);
    std::cin.clear();
#endif
}

void ShowHelp()
{
    EnterAltScreen();
    PrintHelp();
    std::cout << "\n" << Color::Yellow
              << "按 ESC 键返回主界面 ..." << Color::Reset << std::flush;
    WaitForESC();
    LeaveAltScreen();
}

int main()
{
    #ifdef _WIN32
    system("chcp 65001 > nul");
    #endif

    PrintIntro();
    std::array<int, 4> target = generateNum();
    int attempts = 0;
    while(true)
    {
        std::string token = "";
        std::cout << "[" << (attempts + 1) << "] You: ";
        if(!(std::cin >> token))
        {
            std::cout << "输入无效！" <<std::endl;
            std::cin.clear();  // clear failbit
            std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
            continue;
        }

        if(token == "/help")
        {
            std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n'); //clear line left
            ShowHelp();
            continue;
        }

        // Check for input
        bool ok = (token.size() == 4) && 
                    std::all_of(token.begin(), token.end(), 
                    [](unsigned char c){return std::isdigit(c);});

        if (!ok)
        {
            std::cout << "输入无效! 请输入1000~9999内的有效数字\n";
            continue;
        }
        

        int input = std::stoi(token);
        if (input < 1000 || input > 9999)
        {
            std::cout << "输入无效! 请输入1000~9999内的有效数字\n";
            continue;
        }

        attempts ++;

        std::array<int, 4> inputArr{};
        for(size_t i = 0; i < 4; i++)
        {
            inputArr[i] = token[i] - '0';
        }

        int A = 0, B = 0;
        int cntA[10] = {0}, cntB[10] = {0};

        for(size_t i = 0; i < 4; i++)
        {
            if(inputArr[i] == target[i])
            {
                A++;
            }
            else
            {
                ++cntA[inputArr[i]];
                ++cntB[target[i]];
            }
        }

        for(size_t i = 0; i < 10; i++)
        {
            B += std::min(cntA[i], cntB[i]);
        }

        std::cout << input << " - " << Color::Green << A << "A" << 
            Color::Yellow << B << "B"  << Color::Reset << std::endl;
        if(A == 4) break;
    }
    std::string ans;
    for (int d : target) ans += char('0' + d);
    std::cout << Color::Bold << Color::Green << '\n' << line << '\n';
    std::cout << "  🎉 恭喜通关！\n";
    std::cout << "  答案: " << ans << '\n';
    std::cout << "  尝试: " << attempts << " 次\n";
    std::cout << line << '\n' << Color::Reset;

    std::cout << "\n按回车键退出...";
    std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
    std::cin.get();
    
    return 0;
}