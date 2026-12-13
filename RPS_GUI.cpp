#include <windows.h>
#include <commctrl.h>

#include <random>
#include <string>
#include <vector>

enum class GameMode
{
    Computer,
    Versus,
    Duel
};

enum class Phase
{
    Ready,
    ComputerTurn,
    PlayerOneTurn,
    PlayerTwoWait,
    PlayerTwoTurn,
    RoundComplete,
    MatchComplete
};

namespace
{
    const wchar_t kWindowClass[] = L"RpsUltimateArenaWindow";

    constexpr int kRock = 1;
    constexpr int kPaper = 2;
    constexpr int kScissors = 3;

    constexpr int IDC_MODE = 101;
    constexpr int IDC_ROUNDS = 102;
    constexpr int IDC_PLAYER1 = 103;
    constexpr int IDC_PLAYER2 = 104;
    constexpr int IDC_START = 105;
    constexpr int IDC_ROCK = 106;
    constexpr int IDC_PAPER = 107;
    constexpr int IDC_SCISSORS = 108;
    constexpr int IDC_PASS = 109;
    constexpr int IDC_STATUS = 110;
    constexpr int IDC_RESULT = 111;
    constexpr int IDC_SHIELD1 = 112;
    constexpr int IDC_SHIELD2 = 113;
    constexpr int IDC_ROUND = 114;

    HWND gMode = nullptr;
    HWND gRounds = nullptr;
    HWND gPlayer1 = nullptr;
    HWND gPlayer2 = nullptr;
    HWND gStart = nullptr;
    HWND gRock = nullptr;
    HWND gPaper = nullptr;
    HWND gScissors = nullptr;
    HWND gPass = nullptr;
    HWND gStatus = nullptr;
    HWND gResult = nullptr;
    HWND gShield1 = nullptr;
    HWND gShield2 = nullptr;
    HWND gRound = nullptr;
    HFONT gFont = nullptr;

    GameMode gGameMode = GameMode::Computer;
    Phase gPhase = Phase::Ready;
    int gTotalRounds = 3;
    int gRoundNumber = 1;
    int gScore1 = 0;
    int gScore2 = 0;
    int gLives1 = 3;
    int gLives2 = 3;
    int gChoice1 = 0;
    int gChoice2 = 0;
    int gMysteryRound = 0;
    bool gShieldAvailable1 = true;
    bool gShieldAvailable2 = true;
    bool gShieldUsed1 = false;
    bool gShieldUsed2 = false;
    std::wstring gName1 = L"Player 1";
    std::wstring gName2 = L"Player 2";
    std::wstring gHistory;

    std::mt19937& randomEngine()
    {
        static std::random_device device;
        static std::mt19937 engine(device());
        return engine;
    }

    int randomChoice()
    {
        std::uniform_int_distribution<int> choice(1, 3);
        return choice(randomEngine());
    }

    int randomRound(int maximum)
    {
        std::uniform_int_distribution<int> round(1, maximum);
        return round(randomEngine());
    }

    std::wstring choiceName(int choice)
    {
        if (choice == kRock)
            return L"Rock";
        if (choice == kPaper)
            return L"Paper";
        return L"Scissors";
    }

    int findWinner(int first, int second)
    {
        if (first == second)
            return 0;
        if ((first == kRock && second == kScissors) ||
            (first == kPaper && second == kRock) ||
            (first == kScissors && second == kPaper))
            return 1;
        return 2;
    }

    std::wstring getText(HWND control)
    {
        wchar_t buffer[128] = {};
        GetWindowTextW(control, buffer, 128);
        return buffer;
    }

    void setText(HWND control, const std::wstring& text)
    {
        SetWindowTextW(control, text.c_str());
    }

    void appendHistory(const std::wstring& text)
    {
        gHistory += text;
        gHistory += L"\r\n";
        setText(gResult, gHistory);
        SendMessageW(gResult, EM_LINESCROLL, 0, static_cast<LPARAM>(1000));
    }

    void setChoicesEnabled(bool enabled)
    {
        EnableWindow(gRock, enabled ? TRUE : FALSE);
        EnableWindow(gPaper, enabled ? TRUE : FALSE);
        EnableWindow(gScissors, enabled ? TRUE : FALSE);
    }

    void setPassEnabled(bool enabled)
    {
        EnableWindow(gPass, enabled ? TRUE : FALSE);
    }

    void setShieldsEnabled(bool enabled)
    {
        EnableWindow(gShield1, enabled ? TRUE : FALSE);
        EnableWindow(gShield2, enabled ? TRUE : FALSE);
    }

    void updateStatus()
    {
        std::wstring status;
        if (gGameMode == GameMode::Computer)
        {
            status = L"You: " + std::to_wstring(gScore1) +
                     L"   Computer: " + std::to_wstring(gScore2);
        }
        else if (gGameMode == GameMode::Versus)
        {
            status = gName1 + L": " + std::to_wstring(gScore1) +
                     L"   " + gName2 + L": " + std::to_wstring(gScore2);
        }
        else
        {
            status = gName1 + L" - Score " + std::to_wstring(gScore1) +
                     L", Lives " + std::to_wstring(gLives1) +
                     L"   |   " + gName2 + L" - Score " +
                     std::to_wstring(gScore2) + L", Lives " +
                     std::to_wstring(gLives2);
        }

        setText(gStatus, status);
    }

    void updateRoundText()
    {
        if (gGameMode == GameMode::Duel)
            setText(gRound, L"Duel");
        else
            setText(gRound, L"Round " + std::to_wstring(gRoundNumber) +
                            L" of " + std::to_wstring(gTotalRounds));
    }

    void startMatch()
    {
        int modeIndex = static_cast<int>(SendMessageW(gMode, CB_GETCURSEL, 0, 0));
        gGameMode = modeIndex == 1 ? GameMode::Versus :
                    modeIndex == 2 ? GameMode::Duel : GameMode::Computer;

        gName1 = getText(gPlayer1);
        gName2 = getText(gPlayer2);
        if (gName1.empty())
            gName1 = L"Player 1";
        if (gName2.empty())
            gName2 = gGameMode == GameMode::Computer ? L"Computer" : L"Player 2";

        int roundsIndex = static_cast<int>(SendMessageW(gRounds, CB_GETCURSEL, 0, 0));
        gTotalRounds = roundsIndex + 3;
        gRoundNumber = 1;
        gScore1 = 0;
        gScore2 = 0;
        gLives1 = 3;
        gLives2 = 3;
        gChoice1 = 0;
        gChoice2 = 0;
        gShieldAvailable1 = true;
        gShieldAvailable2 = true;
        gShieldUsed1 = false;
        gShieldUsed2 = false;
        gMysteryRound = gGameMode == GameMode::Duel ? randomRound(5) : 0;
        gHistory.clear();

        setText(gResult, L"");
        setText(gPlayer1, gName1);
        setText(gPlayer2, gName2);
        SendMessageW(gShield1, BM_SETCHECK, BST_UNCHECKED, 0);
        SendMessageW(gShield2, BM_SETCHECK, BST_UNCHECKED, 0);

        if (gGameMode == GameMode::Computer)
        {
            gPhase = Phase::ComputerTurn;
            setText(gStatus, L"Choose Rock, Paper, or Scissors.");
        }
        else
        {
            gPhase = Phase::PlayerOneTurn;
            setText(gStatus, gName1 + L", make your choice.");
        }

        setChoicesEnabled(true);
        setPassEnabled(false);
        setShieldsEnabled(gGameMode == GameMode::Duel);
        updateStatus();
        updateRoundText();
    }

    void finishRoundOrMatch()
    {
        if (gGameMode == GameMode::Computer)
        {
            if (gRoundNumber >= gTotalRounds)
                gPhase = Phase::MatchComplete;
            else
            {
                gRoundNumber++;
                gPhase = Phase::ComputerTurn;
                updateRoundText();
                setChoicesEnabled(true);
                setText(gStatus, L"Choose Rock, Paper, or Scissors.");
            }
        }
        else if (gGameMode == GameMode::Versus)
        {
            if (gRoundNumber >= gTotalRounds)
                gPhase = Phase::MatchComplete;
            else
            {
                gRoundNumber++;
                gChoice1 = 0;
                gChoice2 = 0;
                gPhase = Phase::PlayerOneTurn;
                updateRoundText();
                setChoicesEnabled(true);
                setPassEnabled(false);
                setText(gStatus, gName1 + L", make your choice.");
            }
        }
        else
        {
            gChoice1 = 0;
            gChoice2 = 0;
            gRoundNumber++;
            if (gLives1 <= 0 || gLives2 <= 0)
            {
                gPhase = Phase::MatchComplete;
            }
            else
            {
                gPhase = Phase::PlayerOneTurn;
                updateRoundText();
                setChoicesEnabled(true);
                setPassEnabled(false);
                SendMessageW(gShield1, BM_SETCHECK, BST_UNCHECKED, 0);
                SendMessageW(gShield2, BM_SETCHECK, BST_UNCHECKED, 0);
                setText(gStatus, gName1 + L", make your choice.");
            }
        }
    }

    void finishMatchIfNeeded()
    {
        if (gPhase != Phase::MatchComplete)
        {
            setChoicesEnabled(false);
            setPassEnabled(false);
            setText(gStart, L"Play Again");
            updateStatus();
            finishRoundOrMatch();
            return;
        }

        std::wstring result;
        if (gGameMode == GameMode::Duel)
        {
            if (gLives1 <= 0 && gLives2 <= 0)
                result = L"The duel ends in a draw.";
            else if (gLives1 <= 0)
                result = gName2 + L" wins the duel!";
            else if (gLives2 <= 0)
                result = gName1 + L" wins the duel!";
            else if (gScore1 > gScore2)
                result = gName1 + L" wins the duel!";
            else if (gScore2 > gScore1)
                result = gName2 + L" wins the duel!";
            else
                result = L"The duel ends in a draw.";
        }
        else
        {
            if (gScore1 > gScore2)
                result = gGameMode == GameMode::Computer
                             ? L"You win the match!"
                             : gName1 + L" wins the match!";
            else if (gScore2 > gScore1)
                result = gGameMode == GameMode::Computer
                             ? L"Computer wins the match!"
                             : gName2 + L" wins the match!";
            else
                result = L"The match is a draw.";
        }

        appendHistory(L"FINAL: " + result);
        setText(gStatus, result);
        setChoicesEnabled(false);
        setPassEnabled(false);
        setText(gStart, L"Play Again");
        updateStatus();
    }

    void resolveRound()
    {
        int winner = findWinner(gChoice1, gChoice2);
        bool mystery = gGameMode == GameMode::Duel &&
                       gRoundNumber == gMysteryRound;
        int points = mystery ? 2 : 1;

        appendHistory(gName1 + L" chose " + choiceName(gChoice1) +
                      L"  |  " + gName2 + L" chose " + choiceName(gChoice2));

        if (winner == 0)
        {
            appendHistory(L"Round result: Draw.");
        }
        else if (winner == 1)
        {
            appendHistory(L"Round result: " + gName1 + L" wins.");
            gScore1 += gGameMode == GameMode::Duel ? points : 1;
            if (gGameMode == GameMode::Duel)
            {
                if (gShieldUsed2)
                {
                    appendHistory(gName2 + L"'s shield protected a life.");
                    gShieldUsed2 = false;
                }
                else
                {
                    gLives2--;
                }
            }
        }
        else
        {
            appendHistory(L"Round result: " + gName2 + L" wins.");
            gScore2 += gGameMode == GameMode::Duel ? points : 1;
            if (gGameMode == GameMode::Duel)
            {
                if (gShieldUsed1)
                {
                    appendHistory(gName1 + L"'s shield protected a life.");
                    gShieldUsed1 = false;
                }
                else
                {
                    gLives1--;
                }
            }
        }

        if (mystery)
            appendHistory(L"Mystery round: double points.");

        gPhase = Phase::RoundComplete;
        setChoicesEnabled(false);
        setPassEnabled(false);

        if ((gGameMode == GameMode::Duel &&
             (gLives1 <= 0 || gLives2 <= 0)) ||
            (gGameMode == GameMode::Versus &&
             gRoundNumber >= gTotalRounds))
        {
            gPhase = Phase::MatchComplete;
        }

        updateStatus();

        if (gPhase == Phase::MatchComplete)
            finishMatchIfNeeded();
        else
        {
            setText(gStatus, L"Round complete. Press Next Round to continue.");
            setText(gStart, L"Next Round");
        }
    }

    void resolveComputerRound(int playerChoice)
    {
        gChoice1 = playerChoice;
        gChoice2 = randomChoice();
        appendHistory(L"You chose " + choiceName(gChoice1) +
                      L"  |  Computer chose " + choiceName(gChoice2));

        int winner = findWinner(gChoice1, gChoice2);
        if (winner == 0)
        {
            appendHistory(L"Round result: Draw.");
        }
        else if (winner == 1)
        {
            gScore1++;
            appendHistory(L"Round result: You win.");
        }
        else
        {
            gScore2++;
            appendHistory(L"Round result: Computer wins.");
        }

        gPhase = Phase::RoundComplete;
        setChoicesEnabled(false);
        updateStatus();

        if (gRoundNumber >= gTotalRounds)
        {
            gPhase = Phase::MatchComplete;
            finishMatchIfNeeded();
        }
        else
        {
            gRoundNumber++;
            gPhase = Phase::ComputerTurn;
            updateRoundText();
            setText(gStatus, L"Round complete. Choose again.");
            setChoicesEnabled(true);
        }
    }

    void handleChoice(int choice)
    {
        if (gPhase == Phase::ComputerTurn)
        {
            if (gRoundNumber <= gTotalRounds)
            {
                resolveComputerRound(choice);
            }
            return;
        }

        if (gPhase == Phase::PlayerOneTurn)
        {
            gChoice1 = choice;
            setChoicesEnabled(false);

            if (gGameMode == GameMode::Duel)
            {
                gShieldUsed1 = gShieldAvailable1 &&
                              SendMessageW(gShield1, BM_GETCHECK, 0, 0) == BST_CHECKED;
                if (gShieldUsed1)
                {
                    gShieldAvailable1 = false;
                    EnableWindow(gShield1, FALSE);
                }
            }

            gPhase = Phase::PlayerTwoWait;
            setPassEnabled(true);
            setText(gStatus, gName1 + L"'s choice is locked. Pass the device to " +
                             gName2 + L", then press Continue.");
            return;
        }

        if (gPhase == Phase::PlayerTwoTurn)
        {
            gChoice2 = choice;
            setChoicesEnabled(false);

            if (gGameMode == GameMode::Duel)
            {
                gShieldUsed2 = gShieldAvailable2 &&
                              SendMessageW(gShield2, BM_GETCHECK, 0, 0) == BST_CHECKED;
                if (gShieldUsed2)
                {
                    gShieldAvailable2 = false;
                    EnableWindow(gShield2, FALSE);
                }
            }

            resolveRound();
        }
    }

    void handleNextOrStart(HWND)
    {
        if (gPhase == Phase::MatchComplete)
        {
            startMatch();
            setText(gStart, L"Restart");
            return;
        }

        if (gPhase == Phase::RoundComplete)
        {
            finishRoundOrMatch();
            setText(gStart, L"Restart");
            return;
        }

        startMatch();
        setText(gStart, L"Restart");
    }

    void applyFont(HWND window)
    {
        if (gFont)
            SendMessageW(window, WM_SETFONT, reinterpret_cast<WPARAM>(gFont), TRUE);
    }

    HWND createControl(HWND parent, LPCWSTR type, LPCWSTR text, DWORD style,
                       int x, int y, int width, int height, int id)
    {
        HWND control = CreateWindowExW(0, type, text,
                                       WS_CHILD | WS_VISIBLE | style,
                                       x, y, width, height,
                                       parent, reinterpret_cast<HMENU>(static_cast<INT_PTR>(id)),
                                       GetModuleHandleW(nullptr), nullptr);
        applyFont(control);
        return control;
    }

    LRESULT CALLBACK windowProc(HWND window, UINT message, WPARAM wParam, LPARAM lParam)
    {
        switch (message)
        {
        case WM_CREATE:
        {
            gFont = CreateFontW(18, 0, 0, 0, FW_NORMAL, FALSE, FALSE, FALSE,
                                DEFAULT_CHARSET, OUT_DEFAULT_PRECIS,
                                CLIP_DEFAULT_PRECIS, CLEARTYPE_QUALITY,
                                DEFAULT_PITCH | FF_SWISS, L"Segoe UI");

            createControl(window, L"STATIC", L"Mode", 0, 18, 20, 80, 22, 0);
            gMode = createControl(window, L"COMBOBOX", L"", CBS_DROPDOWNLIST | WS_VSCROLL,
                                  100, 15, 180, 100, IDC_MODE);
            SendMessageW(gMode, CB_ADDSTRING, 0, reinterpret_cast<LPARAM>(L"Player vs Computer"));
            SendMessageW(gMode, CB_ADDSTRING, 0, reinterpret_cast<LPARAM>(L"Player vs Player"));
            SendMessageW(gMode, CB_ADDSTRING, 0, reinterpret_cast<LPARAM>(L"Duel Mode"));
            SendMessageW(gMode, CB_SETCURSEL, 0, 0);
            applyFont(gMode);

            createControl(window, L"STATIC", L"Rounds", 0, 300, 20, 60, 22, 0);
            gRounds = createControl(window, L"COMBOBOX", L"", CBS_DROPDOWNLIST | WS_VSCROLL,
                                    370, 15, 80, 100, IDC_ROUNDS);
            SendMessageW(gRounds, CB_ADDSTRING, 0, reinterpret_cast<LPARAM>(L"3"));
            SendMessageW(gRounds, CB_ADDSTRING, 0, reinterpret_cast<LPARAM>(L"4"));
            SendMessageW(gRounds, CB_ADDSTRING, 0, reinterpret_cast<LPARAM>(L"5"));
            SendMessageW(gRounds, CB_SETCURSEL, 0, 0);
            applyFont(gRounds);

            createControl(window, L"STATIC", L"Player 1 / You", 0, 18, 65, 110, 22, 0);
            gPlayer1 = createControl(window, L"EDIT", L"Player 1", ES_AUTOHSCROLL,
                                     130, 62, 150, 26, IDC_PLAYER1);

            createControl(window, L"STATIC", L"Player 2", 0, 300, 65, 70, 22, 0);
            gPlayer2 = createControl(window, L"EDIT", L"Player 2", ES_AUTOHSCROLL,
                                     370, 62, 150, 26, IDC_PLAYER2);

            gStart = createControl(window, L"BUTTON", L"Start Match", BS_PUSHBUTTON,
                                   540, 15, 120, 35, IDC_START);

            gRound = createControl(window, L"STATIC", L"Round 1 of 3",
                                   SS_CENTER, 18, 105, 642, 24, IDC_ROUND);

            gRock = createControl(window, L"BUTTON", L"Rock", BS_PUSHBUTTON,
                                  18, 145, 200, 55, IDC_ROCK);
            gPaper = createControl(window, L"BUTTON", L"Paper", BS_PUSHBUTTON,
                                   238, 145, 200, 55, IDC_PAPER);
            gScissors = createControl(window, L"BUTTON", L"Scissors", BS_PUSHBUTTON,
                                      458, 145, 200, 55, IDC_SCISSORS);

            gShield1 = createControl(window, L"BUTTON", L"Player 1 use shield",
                                     BS_AUTOCHECKBOX, 18, 210, 180, 24, IDC_SHIELD1);
            gShield2 = createControl(window, L"BUTTON", L"Player 2 use shield",
                                     BS_AUTOCHECKBOX, 480, 210, 180, 24, IDC_SHIELD2);

            gPass = createControl(window, L"BUTTON", L"Continue", BS_PUSHBUTTON,
                                  240, 205, 200, 34, IDC_PASS);

            gStatus = createControl(window, L"STATIC", L"Choose a mode and press Start Match.",
                                    SS_CENTER, 18, 250, 642, 40, IDC_STATUS);

            gResult = createControl(window, L"EDIT", L"",
                                    ES_MULTILINE | ES_AUTOVSCROLL | ES_READONLY |
                                    WS_VSCROLL | WS_BORDER,
                                    18, 300, 642, 210, IDC_RESULT);

            setChoicesEnabled(false);
            setPassEnabled(false);
            setShieldsEnabled(false);
            applyFont(gStatus);
            applyFont(gRound);
            applyFont(gResult);
            return 0;
        }

        case WM_COMMAND:
        {
            int id = LOWORD(wParam);
            int notification = HIWORD(wParam);

            if (id >= IDC_ROCK && id <= IDC_SCISSORS)
            {
                if (notification == BN_CLICKED)
                {
                    if (id == IDC_ROCK)
                        handleChoice(kRock);
                    else if (id == IDC_PAPER)
                        handleChoice(kPaper);
                    else
                        handleChoice(kScissors);
                }
            }
            else if (id == IDC_START && notification == BN_CLICKED)
            {
                handleNextOrStart(window);
            }
            else if (id == IDC_PASS && notification == BN_CLICKED)
            {
                if (gPhase == Phase::PlayerTwoWait)
                {
                    gPhase = Phase::PlayerTwoTurn;
                    setPassEnabled(false);
                    setChoicesEnabled(true);
                    setText(gStatus, gName2 + L", make your choice.");
                }
            }
            return 0;
        }

        case WM_DESTROY:
            if (gFont)
                DeleteObject(gFont);
            PostQuitMessage(0);
            return 0;
        }
        return DefWindowProcW(window, message, wParam, lParam);
    }
}

int WINAPI WinMain(HINSTANCE instance, HINSTANCE, LPSTR, int showCommand)
{
    INITCOMMONCONTROLSEX controls{};
    controls.dwSize = sizeof(controls);
    controls.dwICC = ICC_STANDARD_CLASSES;
    InitCommonControlsEx(&controls);

    WNDCLASSEXW windowClass{};
    windowClass.cbSize = sizeof(windowClass);
    windowClass.lpfnWndProc = windowProc;
    windowClass.hInstance = instance;
    windowClass.hCursor = LoadCursorW(nullptr,
                                     reinterpret_cast<LPCWSTR>(IDC_ARROW));
    windowClass.hbrBackground = reinterpret_cast<HBRUSH>(COLOR_WINDOW + 1);
    windowClass.lpszClassName = kWindowClass;

    if (!RegisterClassExW(&windowClass))
        return 1;

    HWND window = CreateWindowExW(
        WS_EX_APPWINDOW,
        kWindowClass,
        L"RPS Ultimate Arena",
        WS_OVERLAPPED | WS_CAPTION | WS_SYSMENU | WS_MINIMIZEBOX,
        CW_USEDEFAULT, CW_USEDEFAULT, 700, 570,
        nullptr, nullptr, instance, nullptr);

    if (!window)
        return 1;

    ShowWindow(window, showCommand);
    UpdateWindow(window);

    MSG message{};
    while (GetMessageW(&message, nullptr, 0, 0) > 0)
    {
        TranslateMessage(&message);
        DispatchMessageW(&message);
    }
    return static_cast<int>(message.wParam);
}
