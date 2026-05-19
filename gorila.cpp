#include <chrono>
#include <cmath>
#include <conio.h>
#include <cstdlib>
#include <ctime>
#include <iostream>
#include <string>
#include <thread>
#include <vector>
#include <windows.h>

using namespace std;

const int WIDTH = 70;
const int HEIGHT = 25;
const double PI = 3.14159265358979323846;

enum class ScreenState {
    Menu,
    Playing,
    GameOver
};

struct Gorilla {
    int x;
    int y;
    char symbol;
};

struct Banana {
    double x;
    double y;
    bool active = false;
};

class GorillaGame {
public:
    GorillaGame() {
        srand((unsigned)time(nullptr));
        ResetGame();
    }

    void Run() {
        HideCursor();

        while (running) {
            Render();

            if (state == ScreenState::Menu) {
                HandleMenu();
            } else if (state == ScreenState::Playing) {
                HandleTurn();
            } else if (state == ScreenState::GameOver) {
                HandleGameOver();
            }
        }
    }

private:
    vector<string> screen;
    vector<int> buildingHeights;
    Gorilla g1, g2;
    Banana banana;
    bool running = true;
    ScreenState state = ScreenState::Menu;
    int currentPlayer = 1;
    string winnerText;

    void ResetGame() {
        screen.assign(HEIGHT, string(WIDTH, ' '));
        buildingHeights.clear();

        GenerateBuildings();

        g1 = {8, HEIGHT - buildingHeights[8] - 1, '1'};
        g2 = {WIDTH - 10, HEIGHT - buildingHeights[WIDTH - 10] - 1, '2'};

        currentPlayer = 1;
        banana.active = false;
        winnerText.clear();
        state = ScreenState::Menu;
    }

    void GenerateBuildings() {
        int x = 0;
        while (x < WIDTH) {
            int w = 5 + rand() % 4;
            int h = 4 + rand() % 10;

            for (int i = 0; i < w && x < WIDTH; i++, x++) {
                buildingHeights.push_back(h);
                for (int y = HEIGHT - 1; y >= HEIGHT - h; y--) {
                    screen[y][x] = '#';
                }
            }
        }
    }

    void RedrawScene() {
        screen.assign(HEIGHT, string(WIDTH, ' '));

        for (int x = 0; x < WIDTH; x++) {
            int h = buildingHeights[x];
            for (int y = HEIGHT - 1; y >= HEIGHT - h; y--) {
                screen[y][x] = '#';
            }
        }

        if (Inside(g1.x, g1.y)) screen[g1.y][g1.x] = g1.symbol;
        if (Inside(g2.x, g2.y)) screen[g2.y][g2.x] = g2.symbol;
        if (banana.active && Inside((int)banana.x, (int)banana.y)) {
            screen[(int)banana.y][(int)banana.x] = 'o';
        }
    }

    void Render() {
        HANDLE console = GetStdHandle(STD_OUTPUT_HANDLE);
        COORD origin{0, 0};
        SetConsoleCursorPosition(console, origin);

        if (state == ScreenState::Menu) {
            cout << "====================================\n";
            cout << "       GORILAS BASICO EN C++        \n";
            cout << "====================================\n\n";
            cout << "Dos gorilas se lanzan bananas.\n";
            cout << "Debes elegir angulo y potencia.\n\n";
            cout << "1. Iniciar juego\n";
            cout << "ESC. Salir\n";
            return;
        }

        RedrawScene();

        cout << "GORILAS BASICO - Jugador " << currentPlayer << "\n";
        cout << "Gorila 1 = 1   Gorila 2 = 2   Banana = o\n\n";

        for (const auto& row : screen) {
            cout << row << "\n";
        }

        if (state == ScreenState::GameOver) {
            cout << "\n" << winnerText << "\n";
            cout << "Presiona R para reiniciar o ESC para salir.\n";
        }
    }

    void HandleMenu() {
        int key = _getch();
        if (key == '1' || key == 13) {
            state = ScreenState::Playing;
        } else if (key == 27) {
            running = false;
        }
    }

    void HandleTurn() {
        double angle, power;
        cout << "\nJugador " << currentPlayer << ", ingresa angulo: ";
        cin >> angle;
        cout << "Jugador " << currentPlayer << ", ingresa potencia: ";
        cin >> power;

        LaunchBanana(angle, power);

        if (state == ScreenState::Playing) {
            currentPlayer = (currentPlayer == 1) ? 2 : 1;
        }
    }

    void LaunchBanana(double angle, double power) {
        Gorilla shooter = (currentPlayer == 1) ? g1 : g2;
        Gorilla target = (currentPlayer == 1) ? g2 : g1;

        double radians = angle * PI / 180.0;
        double vx = cos(radians) * power * 0.2;
        double vy = sin(radians) * power * 0.2;

        if (currentPlayer == 2) {
            vx = -vx;
        }

        banana.x = shooter.x;
        banana.y = shooter.y - 1;
        banana.active = true;

        const double g = 0.35;
        double t = 0.0;

        while (banana.active) {
            banana.x = shooter.x + vx * t;
            banana.y = shooter.y - vy * t + 0.5 * g * t * t;

            RedrawScene();
            RenderFrame();

            if (!Inside((int)banana.x, (int)banana.y)) {
                banana.active = false;
                break;
            }

            int bx = (int)banana.x;
            int by = (int)banana.y;

            if (screen[by][bx] == '#') {
                banana.active = false;
                break;
            }

            if (bx == target.x && by == target.y) {
                banana.active = false;
                winnerText = "Jugador " + to_string(currentPlayer) + " gana!";
                state = ScreenState::GameOver;
                break;
            }

            t += 0.35;
            std::this_thread::sleep_for(std::chrono::milliseconds(70));
        }
    }

    void RenderFrame() {
        HANDLE console = GetStdHandle(STD_OUTPUT_HANDLE);
        COORD origin{0, 0};
        SetConsoleCursorPosition(console, origin);

        cout << "GORILAS BASICO - Jugador " << currentPlayer << "\n";
        cout << "Gorila 1 = 1   Gorila 2 = 2   Banana = o\n\n";

        for (const auto& row : screen) {
            cout << row << "\n";
        }
    }

    void HandleGameOver() {
        int key = _getch();
        if (key == 'r' || key == 'R') {
            ResetGame();
        } else if (key == 27) {
            running = false;
        }
    }

    bool Inside(int x, int y) {
        return x >= 0 && x < WIDTH && y >= 0 && y < HEIGHT;
    }

    void HideCursor() {
        HANDLE console = GetStdHandle(STD_OUTPUT_HANDLE);
        CONSOLE_CURSOR_INFO cursorInfo;
        GetConsoleCursorInfo(console, &cursorInfo);
        cursorInfo.bVisible = FALSE;
        SetConsoleCursorInfo(console, &cursorInfo);
    }
};

int main() {
    GorillaGame game;
    game.Run();
    return 0;
}
