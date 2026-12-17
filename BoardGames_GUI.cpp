#define NOMINMAX
#include <windows.h>
#include <array>
#include <cctype>
#include <cstdlib>
#include <memory>
#include <string>
#include <vector>

#include "BoardGame_Framework.h"
#include "SmartAI.h"
#include "SUS_Game.h"
#include "Connect4_Game.h"
#include "5x5_TicTacToe.h"
#include "Word_TicTacToe.h"
#include "Misere_Game.h"
#include "Diamond_Game.h"
#include "FourByFour_Game.h"
#include "Pyramid_Game.h"
#include "Numerical_Game.h"
#include "infinity_tictactoes.h"
#include "Memory_Game.h"
using namespace std;

HWND g_gameCombo = nullptr;
HWND g_modeCombo = nullptr;
HWND g_inputLabel = nullptr;
HWND g_inputEdit = nullptr;
HWND g_statusText = nullptr;
HWND g_cells[7][7] = {};
HFONT g_uiFont = nullptr;
HFONT g_cellFont = nullptr;

unique_ptr<bgf::GameEngine<char>> g_charGame;
unique_ptr<bgf::GameEngine<int>> g_intGame;
shared_ptr<SUSBoard> g_susBoard;
shared_ptr<NumericalBoard> g_numBoard;

int g_currentGame = 0;
int g_rows = 3;
int g_cols = 3;
int g_selRow = -1;
int g_selCol = -1;

const char* GAME_NAMES[11] = {
    "1. SUS (3x3)",
    "2. Four-in-a-Row (6x7)",
    "3. 5x5 Tic-Tac-Toe",
    "4. Word Tic-Tac-Toe",
    "5. Misere Tic-Tac-Toe",
    "6. Diamond Tic-Tac-Toe",
    "7. 4x4 Tic-Tac-Toe",
    "8. Pyramid Tic-Tac-Toe",
    "9. Numerical Tic-Tac-Toe",
    "10. Infinity Tic-Tac-Toe",
    "11. Memory Tic-Tac-Toe"
};

void ClearGridButtons() {
    for (int r = 0; r < 7; r++) {
        for (int c = 0; c < 7; c++) {
            if (g_cells[r][c]) {
                DestroyWindow(g_cells[r][c]);
                g_cells[r][c] = nullptr;
            }
        }
    }
}

void CreateGridButtons(HWND hwnd, int rows, int cols) {
    ClearGridButtons();
    g_rows = rows;
    g_cols = cols;

    int areaW = 460;
    int areaH = 420;
    int gap = 6;
    int btnW = (areaW - (cols - 1) * gap) / cols;
    int btnH = (areaH - (rows - 1) * gap) / rows;
    int sz = (btnW < btnH) ? btnW : btnH;
    if (sz > 105) sz = 105;

    int totalW = cols * sz + (cols - 1) * gap;
    int startX = 20 + (areaW - totalW) / 2;
    int startY = 125;

    if (g_cellFont) DeleteObject(g_cellFont);
    int fontSize = (sz >= 80) ? 40 : (sz >= 60 ? 28 : 22);
    g_cellFont = CreateFontA(fontSize, 0, 0, 0, FW_BOLD, FALSE, FALSE, FALSE,
        DEFAULT_CHARSET, OUT_DEFAULT_PRECIS, CLIP_DEFAULT_PRECIS,
        DEFAULT_QUALITY, DEFAULT_PITCH | FF_SWISS, "Segoe UI");

    for (int r = 0; r < rows; r++) {
        for (int c = 0; c < cols; c++) {
            int id = 100 + r * 7 + c;
            g_cells[r][c] = CreateWindowA("BUTTON", " ", WS_VISIBLE | WS_CHILD,
                startX + c * (sz + gap), startY + r * (sz + gap), sz, sz,
                hwnd, (HMENU)(INT_PTR)id, nullptr, nullptr);
            SendMessageA(g_cells[r][c], WM_SETFONT, (WPARAM)g_cellFont, TRUE);
        }
    }
}

void UpdateScreen(HWND hwnd) {
    bool isOver = false;
    string statusLine;

    if (g_currentGame == 8 && g_intGame) {
        const auto mat = g_intGame->get_board().get_display_matrix();
        isOver = (g_intGame->get_status() != bgf::GameStatus::IN_PROGRESS);
        for (int r = 0; r < g_rows; r++) {
            for (int c = 0; c < g_cols; c++) {
                string lbl = (mat[r][c] == 0) ? " " : to_string(mat[r][c]);
                SetWindowTextA(g_cells[r][c], lbl.c_str());
                EnableWindow(g_cells[r][c], !isOver);
            }
        }
        if (isOver) {
            statusLine = g_intGame->get_status_message();
        } else {
            int sym = g_intGame->get_current_player().get_symbol();
            auto avail = g_numBoard->get_available_numbers(sym);
            statusLine = "Turn: " + g_intGame->get_current_player().get_name() + " | Left:";
            for (int n : avail) statusLine += " " + to_string(n);
        }
    }
    else if (g_charGame) {
        const auto mat = g_charGame->get_board().get_display_matrix();
        isOver = (g_charGame->get_status() != bgf::GameStatus::IN_PROGRESS);
        for (int r = 0; r < g_rows; r++) {
            for (int c = 0; c < g_cols; c++) {
                char ch = mat[r][c];
                bool hideCell = ((g_currentGame == 5 || g_currentGame == 7) && ch == ' ');
                if (hideCell) {
                    ShowWindow(g_cells[r][c], SW_HIDE);
                } else {
                    ShowWindow(g_cells[r][c], SW_SHOW);
                    string lbl = (ch == '.' || ch == ' ') ? " " : string(1, ch);
                    SetWindowTextA(g_cells[r][c], lbl.c_str());
                    EnableWindow(g_cells[r][c], !isOver);
                }
            }
        }
        if (isOver) {
            statusLine = g_charGame->get_status_message();
            if (g_currentGame == 0 && g_susBoard) {
                statusLine += "  (S: " + to_string(g_susBoard->get_score_s()) +
                              " | U: " + to_string(g_susBoard->get_score_u()) + ")";
            }
        } else {
            statusLine = "Turn: " + g_charGame->get_current_player().get_name() +
                         " (" + string(1, g_charGame->get_current_player().get_symbol()) + ")";
            if (g_currentGame == 0 && g_susBoard) {
                statusLine += "  | S: " + to_string(g_susBoard->get_score_s()) +
                              "  U: " + to_string(g_susBoard->get_score_u());
            }
            if (g_currentGame == 6 && g_selRow != -1) {
                statusLine += "  | Selected (" + to_string(g_selRow) + "," + to_string(g_selCol) + ")";
            }
        }
    }

    SetWindowTextA(g_statusText, statusLine.c_str());
    if (isOver) {
        MessageBoxA(hwnd, statusLine.c_str(), "Game Over", MB_OK);
    }
}

void StartSelectedGame(HWND hwnd) {
    g_currentGame = (int)SendMessageA(g_gameCombo, CB_GETCURSEL, 0, 0);
    int mode = (int)SendMessageA(g_modeCombo, CB_GETCURSEL, 0, 0);
    if (g_currentGame < 0) g_currentGame = 0;
    if (mode < 0) mode = 0;

    g_charGame.reset();
    g_intGame.reset();
    g_susBoard.reset();
    g_numBoard.reset();
    g_selRow = -1;
    g_selCol = -1;

    bool needInput = (g_currentGame == 3 || g_currentGame == 8);
    ShowWindow(g_inputLabel, needInput ? SW_SHOW : SW_HIDE);
    ShowWindow(g_inputEdit, needInput ? SW_SHOW : SW_HIDE);
    if (g_currentGame == 3) {
        SetWindowTextA(g_inputLabel, "Letter (A-Z):");
        SetWindowTextA(g_inputEdit, "A");
    } else if (g_currentGame == 8) {
        SetWindowTextA(g_inputLabel, "Number (1-9):");
        SetWindowTextA(g_inputEdit, "1");
    }

    if (g_currentGame == 8) {
        g_numBoard = make_shared<NumericalBoard>();
        auto p1 = make_shared<bgf::Player<int>>("Player 1 (Odd)", 1, bgf::PlayerType::HUMAN);
        shared_ptr<bgf::Player<int>> p2;
        if (mode == 0) p2 = make_shared<bgf::Player<int>>("Player 2 (Even)", 2, bgf::PlayerType::HUMAN);
        else p2 = make_shared<bgf::RandomPlayer<int>>("Random (Even)", 2);
        g_intGame = make_unique<bgf::GameEngine<int>>(g_numBoard, array{ p1, p2 }, nullptr);
        CreateGridButtons(hwnd, 3, 3);
        UpdateScreen(hwnd);
        return;
    }

    shared_ptr<bgf::Board<char>> board;
    char s1 = 'X', s2 = 'O';
    int aiDepth = 4;

    if (g_currentGame == 0) { g_susBoard = make_shared<SUSBoard>(); board = g_susBoard; s1 = 'S'; s2 = 'U'; aiDepth = 9; }
    else if (g_currentGame == 1) { board = make_shared<Connect4Board>(); aiDepth = 4; }
    else if (g_currentGame == 2) { board = make_shared<FiveByFiveBoard>(); aiDepth = 3; }
    else if (g_currentGame == 3) {
        try { board = make_shared<WordTicTacToeBoard>("dic.txt"); }
        catch (...) {
            MessageBoxA(hwnd, "Could not open dic.txt in the program folder.", "Error", MB_OK | MB_ICONERROR);
            return;
        }
        aiDepth = 1;
    }
    else if (g_currentGame == 4) { board = make_shared<MisereBoard>(); aiDepth = 9; }
    else if (g_currentGame == 5) { board = make_shared<DiamondBoard>(); aiDepth = 3; }
    else if (g_currentGame == 6) { board = make_shared<FourByFourBoard>(); aiDepth = 4; }
    else if (g_currentGame == 7) { board = make_shared<PyramidBoard>(); aiDepth = 9; }
    else if (g_currentGame == 9) { board = make_shared<infinity_tictactoes_Board>(); }
    else { board = make_shared<MemoryBoard>(); }

    auto p1 = make_shared<bgf::Player<char>>("Player 1", s1, bgf::PlayerType::HUMAN);
    shared_ptr<bgf::Player<char>> p2;
    bool isGroupGame = (g_currentGame >= 8);

    if (mode == 0) {
        p2 = make_shared<bgf::Player<char>>("Player 2", s2, bgf::PlayerType::HUMAN);
    } else if (mode == 1 || isGroupGame) {
        if (g_currentGame == 3) p2 = make_shared<WordRandomPlayer>("Random", s2);
        else p2 = make_shared<bgf::RandomPlayer<char>>("Random", s2);
    } else {
        p2 = make_shared<SmartAIPlayer<char>>("Smart AI", s2, s1, aiDepth);
    }

    g_charGame = make_unique<bgf::GameEngine<char>>(board, array{ p1, p2 }, nullptr);
    CreateGridButtons(hwnd, board->get_rows(), board->get_columns());
    UpdateScreen(hwnd);
}

void HandleCellClick(HWND hwnd, int row, int col) {
    if (g_currentGame == 8 && g_intGame) {
        char buf[16] = {};
        GetWindowTextA(g_inputEdit, buf, 16);
        int num = atoi(buf);
        if (g_intGame->submit_move(bgf::Move<int>(row, col, num))) {
            g_intGame->step_ai();
            UpdateScreen(hwnd);
        }
        return;
    }

    if (!g_charGame) return;
    char sym = g_charGame->get_current_player().get_symbol();

    if (g_currentGame == 3) {
        char buf[16] = {};
        GetWindowTextA(g_inputEdit, buf, 16);
        char ch = (char)toupper((unsigned char)buf[0]);
        if (ch < 'A' || ch > 'Z') return;
        if (g_charGame->submit_move(bgf::Move<char>(row, col, ch))) {
            g_charGame->step_ai();
            UpdateScreen(hwnd);
        }
        return;
    }

    if (g_currentGame == 6) {
        const auto mat = g_charGame->get_board().get_board_matrix();
        if (g_selRow == -1) {
            if (mat[row][col] == sym) {
                g_selRow = row;
                g_selCol = col;
                UpdateScreen(hwnd);
            }
            return;
        }
        if (mat[row][col] == sym) {
            g_selRow = row;
            g_selCol = col;
            UpdateScreen(hwnd);
            return;
        }
        if (g_charGame->submit_move(bgf::Move<char>(row, col, sym, g_selRow, g_selCol))) {
            g_selRow = -1;
            g_selCol = -1;
            g_charGame->step_ai();
            UpdateScreen(hwnd);
        } else {
            g_selRow = -1;
            g_selCol = -1;
            UpdateScreen(hwnd);
        }
        return;
    }

    if (g_charGame->submit_move(bgf::Move<char>(row, col, sym))) {
        g_charGame->step_ai();
        UpdateScreen(hwnd);
    }
}

LRESULT CALLBACK WindowProc(HWND hwnd, UINT msg, WPARAM wParam, LPARAM lParam) {
    if (msg == WM_CREATE) {
        g_uiFont = CreateFontA(17, 0, 0, 0, FW_NORMAL, FALSE, FALSE, FALSE,
            DEFAULT_CHARSET, OUT_DEFAULT_PRECIS, CLIP_DEFAULT_PRECIS,
            DEFAULT_QUALITY, DEFAULT_PITCH | FF_SWISS, "Segoe UI");

        g_gameCombo = CreateWindowA("COMBOBOX", "", WS_VISIBLE | WS_CHILD | CBS_DROPDOWNLIST | WS_VSCROLL,
            20, 15, 220, 260, hwnd, (HMENU)10, nullptr, nullptr);
        for (int i = 0; i < 11; i++) SendMessageA(g_gameCombo, CB_ADDSTRING, 0, (LPARAM)GAME_NAMES[i]);
        SendMessageA(g_gameCombo, CB_SETCURSEL, 0, 0);
        SendMessageA(g_gameCombo, WM_SETFONT, (WPARAM)g_uiFont, TRUE);

        g_modeCombo = CreateWindowA("COMBOBOX", "", WS_VISIBLE | WS_CHILD | CBS_DROPDOWNLIST,
            250, 15, 140, 120, hwnd, (HMENU)11, nullptr, nullptr);
        SendMessageA(g_modeCombo, CB_ADDSTRING, 0, (LPARAM)"2 Players");
        SendMessageA(g_modeCombo, CB_ADDSTRING, 0, (LPARAM)"vs Random");
        SendMessageA(g_modeCombo, CB_ADDSTRING, 0, (LPARAM)"vs Smart AI");
        SendMessageA(g_modeCombo, CB_SETCURSEL, 2, 0);
        SendMessageA(g_modeCombo, WM_SETFONT, (WPARAM)g_uiFont, TRUE);

        HWND startBtn = CreateWindowA("BUTTON", "Start", WS_VISIBLE | WS_CHILD,
            400, 15, 80, 28, hwnd, (HMENU)12, nullptr, nullptr);
        SendMessageA(startBtn, WM_SETFONT, (WPARAM)g_uiFont, TRUE);

        g_inputLabel = CreateWindowA("STATIC", "Letter (A-Z):", WS_CHILD,
            20, 52, 110, 24, hwnd, (HMENU)14, nullptr, nullptr);
        SendMessageA(g_inputLabel, WM_SETFONT, (WPARAM)g_uiFont, TRUE);

        g_inputEdit = CreateWindowA("EDIT", "A", WS_CHILD | WS_BORDER | ES_CENTER,
            135, 50, 60, 24, hwnd, (HMENU)13, nullptr, nullptr);
        SendMessageA(g_inputEdit, WM_SETFONT, (WPARAM)g_uiFont, TRUE);

        g_statusText = CreateWindowA("STATIC", "Ready", WS_VISIBLE | WS_CHILD | SS_CENTER,
            20, 88, 460, 28, hwnd, nullptr, nullptr, nullptr);
        SendMessageA(g_statusText, WM_SETFONT, (WPARAM)g_uiFont, TRUE);

        StartSelectedGame(hwnd);
        return 0;
    }

    if (msg == WM_COMMAND) {
        int id = LOWORD(wParam);
        if (id == 12) {
            StartSelectedGame(hwnd);
        } else if (id >= 100 && id < 149) {
            int idx = id - 100;
            HandleCellClick(hwnd, idx / 7, idx % 7);
        }
        return 0;
    }

    if (msg == WM_DESTROY) {
        PostQuitMessage(0);
        return 0;
    }

    return DefWindowProcA(hwnd, msg, wParam, lParam);
}

int WINAPI WinMain(HINSTANCE hInstance, HINSTANCE, LPSTR, int nCmdShow) {
    WNDCLASSA wc = {};
    wc.lpfnWndProc = WindowProc;
    wc.hInstance = hInstance;
    wc.lpszClassName = "FCAIBoardGamesWindow";
    wc.hbrBackground = (HBRUSH)(COLOR_WINDOW + 1);
    RegisterClassA(&wc);

    HWND hwnd = CreateWindowA("FCAIBoardGamesWindow", "FCAI Board Games Suite",
        WS_OVERLAPPEDWINDOW & ~WS_THICKFRAME & ~WS_MAXIMIZEBOX,
        CW_USEDEFAULT, CW_USEDEFAULT, 515, 600,
        nullptr, nullptr, hInstance, nullptr);

    ShowWindow(hwnd, nCmdShow);

    MSG msg;
    while (GetMessageA(&msg, nullptr, 0, 0)) {
        TranslateMessage(&msg);
        DispatchMessageA(&msg);
    }
    return 0;
}
