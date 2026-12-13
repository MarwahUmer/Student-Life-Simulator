#include "raylib.h"
#include <cstdlib>
#include <ctime>
#include <string>
using namespace std;

#define DARKPURPLE Color{73, 54, 94, 255}
#define PINK Color{245, 190, 210, 255}

// all the player's stats in one struct
struct Player {
    int money;
    int energy;
    int stress;
    int knowledge;
    int socialising;
};

// keeps a number between low and high
int Limit(int value, int low, int high) {
    if (value < low) return low;
    if (value > high) return high;
    return value;
}

int main() {
    InitWindow(1000, 700, "Student Life Simulator");
    SetTargetFPS(60);
    srand(time(0));   // different random numbers every run

    // everything gets drawn on this 1000x700 canvas first and then stretched
    // to the window. that is what makes fullscreen (F11) work.
    RenderTexture2D canvas = LoadRenderTexture(1000, 700);

    Player player = { 500, 100, 20, 0, 0 };   // money, energy, stress, knowledge, socialising
    string PlayerName = "";
    bool gamestarted = false;
    bool gamefinished = false;
    int selectactivity = 0;          // 1 study, 2 work, 3 rest, 4 socialise
    bool activitychosen = false;     // true once today's activity is done
    int CurrentDay = 1;
    Color skin = Color{ 255, 220, 185, 255 };

    // text for the menu and the stats list
    const char* names[4] = { "Study", "Work", "Rest", "Socialise" };
    const char* labels[5] = { "Money", "Energy", "Stress", "Knowledge", "Socialising" };

    // surprise test (2 questions, can show up on a random day)
    int surprisetest = 0;            // how many tests we already had
    bool surprisetestactive = false;
    bool teststarted = false;
    int testquestion = 1;
    int testscore = 0;
    string testQ[2] = { "Which one is a comment in C++?", "How many times does for(i=0; i<4; i++) run?" };
    string testOpt[2][3] = { { "// text", "## text", "<!-- text -->" },
                             { "3", "4", "5" } };
    int testAnswer[2] = { 1, 2 };    // number of the correct option

    // study (2 questions per session, gives knowledge)
    bool studystarted = false;
    bool studyfinished = false;
    int studyquestion = 0;           // 0 = intro screen, 1 and 2 = the questions
    int questionIndex = 0;           // where we are in the list below
    int studyscore = 0;
    string studyQuestions[10] = {
        "Which symbol ends a C++ statement?",
        "Which type stores a whole number?",
        "Which type stores text?",
        "What does cout do?",
        "Which keyword makes a loop?",
        "What is the first index of an array?",
        "Which operator checks if two values are equal?",
        "What does 7 % 3 give?",
        "A bool can store...",
        "What does int x = 5; do?" };
    string studyOptions[10][3] = {
        { ";", ":", "." },{ "string", "float", "int" },{ "int", "bool", "string" },
        { "reads input", "prints output", "adds numbers" },{ "if", "else", "for" },
        { "0", "1", "-1" },{ "=", "==", "!=" },{ "2", "1", "3" },
        { "any text", "decimal numbers", "true or false" },
        { "Creates a variable x", "Prints 5", "Starts a loop" } };
    int studyAnswer[10] = { 1, 3, 3, 2, 3, 1, 2, 2, 3, 1 };

    // pizza shop (the work activity)
    bool workstarted = false;
    int customer = 1;                // customer number, 1 to 5
    int pizzaOrder = 0;              // what the customer wants: 1, 2 or 3
    int correctOrders = 0;
    bool Ordershown = false;         // false = we still need to make a new order
    bool pizzaserved = false;        // true when all 5 customers are done
    float orderTimer = 0;            // seconds the customer is still willing to wait
    int streak = 0;                  // right orders in a row
    int earned = 0;                  // money from this shift
    string pizzaMessage = "";
    const char* pizzaNames[3] = { "Margherita", "Cheese", "Chicken" };
    int pizzaPrice[3] = { 3, 4, 5 };
   

    // rest and socialise
    bool reststarted = false;
    bool morningMessage = false;
    bool socialisingstarted = false;
    bool socialisingDone = false;
    int socialchoice = 0;

    // final quiz on day 15
    bool finalquiz = false;
    int quizStep = 0;                // 0 intro, 1 questions, 2 result
    int quizQ = 0, quizScore = 0;    // question number (0 to 4) and right answers so far
    int quizBonus = 0, quizTotal = 0;
    const char* grades[6] = { "F", "F", "F", "C", "B", "A" };
    string quizQuestions[5] = { "What does a while loop do?", "for(i=0; i<3; i++) runs how many times?",
                                "What does a struct do?", "What is a bug?",
                                "Which operator means AND in C++?" };
    string quizOptions[5][3] = { { "Runs once", "Repeats while a condition is true", "Stops the program" },
                                 { "3", "2", "4" },
                                 { "Draws a shape", "Plays a sound", "Groups related variables" },
                                 { "A mistake in the code", "A new feature", "A type of loop" },
                                 { "||", "&&", "!" } };
    int quizAnswer[5] = { 2, 1, 3, 1, 2 };

    while (!WindowShouldClose())
    {
        // F11 = fullscreen on/off
        if (IsKeyPressed(KEY_F11)) {
            int m = GetCurrentMonitor();
            if (IsWindowFullscreen()) { ToggleFullscreen(); SetWindowSize(1000, 700); }
            else { SetWindowSize(GetMonitorWidth(m), GetMonitorHeight(m)); ToggleFullscreen(); }
        }

        // pick = number key pressed this frame (1 to 4), 0 if none
        int pick = 0;
        for (int k = 1; k <= 4; k++)
            if (IsKeyPressed(KEY_ZERO + k)) pick = k;

        // busy = something is already going on, so no new activity can start
        bool busy = workstarted || studystarted || studyfinished || reststarted || socialisingstarted || surprisetestactive || finalquiz;

        // choose an activity (one per day)
        if (gamestarted && !activitychosen && !busy) {
            if (pick == 1 && questionIndex < 10) {
                selectactivity = 1;
                studystarted = true;
            }
            else if (pick == 2) {
                selectactivity = 2;
                workstarted = true;
                customer = 1; correctOrders = 0; streak = 0; earned = 0;
                pizzaOrder = 0; Ordershown = false; pizzaserved = false; pizzaMessage = "";
            }
            else if (pick == 3) {
                selectactivity = 3;
                reststarted = true;
            }
            else if (pick == 4) {
                selectactivity = 4;
                socialisingstarted = true;
                socialchoice = 0;
                socialisingDone = false;
            }
        }

        // pizza shop
        if (workstarted && !pizzaserved) {
            if (!Ordershown) {
                // new customer. the answer keys are ignored on this frame, otherwise the
                // key that started the work activity would count as an answer
                pizzaOrder = rand() % 3 + 1;
                orderTimer = 6.0f - customer * 0.5f;     // later customers wait less
                Ordershown = true;
            }
            else {
                orderTimer -= GetFrameTime();
                if ((pick >= 1 && pick <= 3) || orderTimer <= 0) {   // answered or ran out of time
                    if (pick == pizzaOrder) {
                        int pay = pizzaPrice[pizzaOrder - 1] + streak;
                        earned += pay;
                        correctOrders++;
                        streak++;
                        pizzaMessage = TextFormat("Yum! +$%d", pay);
                    }
                    else {
                        streak = 0;
                        pizzaMessage = (pick >= 1 && pick <= 3) ? "Wrong pizza!" : "Too slow!";
                    }
                    customer++;
                    Ordershown = false;
                    if (customer > 5) {
                        pizzaserved = true;
                        if (correctOrders == 5) earned += 5;   // bonus for no mistakes
                    }
                }
            }
        }
        if (workstarted && pizzaserved && IsKeyPressed(KEY_ENTER)) {
            player.money += earned;
            player.energy -= 10;
            workstarted = false;
            Ordershown = false;
            pizzaserved = false;
            activitychosen = true;
        }

        // next day (N)
        if (gamestarted && activitychosen && !surprisetestactive && IsKeyPressed(KEY_N)) {
            if (CurrentDay < 15) {
                CurrentDay++;
                activitychosen = false;
                selectactivity = 0;
                // 20% chance of a surprise test, max 2 in the whole game
                if (CurrentDay <= 14 && surprisetest < 2 && rand() % 100 < 20) {
                    surprisetestactive = true;
                    surprisetest++;
                }
                if (CurrentDay == 15) {
                    finalquiz = true;
                    quizBonus = Limit(player.knowledge / 30, 0, 2);   // every 30 knowledge = 1 bonus point, max 2
                }
            }
        }

        // rest
        if (reststarted && IsKeyPressed(KEY_ENTER)) {
            if (!morningMessage) {            // first enter = go to sleep
                player.energy += 20;
                player.stress -= 10;
                morningMessage = true;
            }
            else {                            // second enter = wake up, done
                morningMessage = false;
                reststarted = false;
                activitychosen = true;
            }
        }

        // socialise
        if (socialisingstarted && !socialisingDone && (pick == 1 || pick == 2)) {
            socialchoice = pick;
            if (pick == 1) { player.money -= 10; player.socialising += 15; }
            else { player.socialising += 25; player.stress += 5; }
            socialisingDone = true;
        }
        if (socialisingstarted && socialisingDone && IsKeyPressed(KEY_ENTER)) {
            socialisingstarted = false;
            socialisingDone = false;
            socialchoice = 0;
            activitychosen = true;
        }

        // study
        if (studystarted && studyquestion == 0 && IsKeyPressed(KEY_ENTER)) studyquestion = 1;

        if (studystarted && (studyquestion == 1 || studyquestion == 2) && pick >= 1 && pick <= 3) {
            int q = questionIndex + studyquestion - 1;      // position in the question list
            if (pick == studyAnswer[q]) studyscore++;
            else player.stress += 5;                        // wrong answer = more stress
            studyquestion++;
        }
        if (studystarted && studyquestion > 2) {            // both questions answered
            player.knowledge += studyscore * 5;
            player.energy -= 10;
            player.stress += 5;
            studyfinished = true;
            studystarted = false;
            studyquestion = 0;
            questionIndex += 2;                             // next session uses the next 2 questions
        }
        if (studyfinished && IsKeyPressed(KEY_ENTER)) {
            studyfinished = false;
            studyscore = 0;
            activitychosen = true;
        }

        // surprise test
        if (surprisetestactive && !teststarted && IsKeyPressed(KEY_ENTER)) teststarted = true;
        else if (surprisetestactive && teststarted && pick >= 1 && pick <= 3) {
            if (pick == testAnswer[testquestion - 1]) testscore++;
            testquestion++;
            if (testquestion > 2) {
                player.knowledge += testscore * 10;
                surprisetestactive = false;
                teststarted = false;
                testquestion = 1;
                testscore = 0;
            }
        }

        // final quiz
        if (finalquiz && quizStep == 0 && IsKeyPressed(KEY_ENTER)) quizStep = 1;
        else if (finalquiz && quizStep == 1 && pick >= 1 && pick <= 3) {
            if (pick == quizAnswer[quizQ]) quizScore++;
            quizQ++;
            if (quizQ == 5) {
                quizTotal = Limit(quizScore + quizBonus, 0, 5);   // the grade is out of 5
                quizStep = 2;
            }
        }
        else if (finalquiz && quizStep == 2 && IsKeyPressed(KEY_ENTER)) {
            finalquiz = false;
            gamefinished = true;
        }

        // play again (R on the last screen), put everything back to the start
        if (gamefinished && IsKeyPressed(KEY_R)) {
            player = { 500, 100, 20, 0, 0 };
            CurrentDay = 1;
            selectactivity = surprisetest = testscore = studyquestion = questionIndex = studyscore = socialchoice = 0;
            quizStep = quizQ = quizScore = quizBonus = quizTotal = 0;
            testquestion = 1;
            gamefinished = activitychosen = surprisetestactive = teststarted = finalquiz = false;
            studystarted = studyfinished = workstarted = Ordershown = pizzaserved = false;
            reststarted = morningMessage = socialisingstarted = socialisingDone = false;
        }

        // stats can't go out of range
        player.energy = Limit(player.energy, 0, 100);
        player.stress = Limit(player.stress, 0, 100);
        player.socialising = Limit(player.socialising, 0, 100);
        player.money = Limit(player.money, 0, 1000000);

        // drawing (onto the canvas)
        BeginTextureMode(canvas);
        ClearBackground(Color{ 233, 221, 245, 255 });

        if (!gamestarted)
        {
            // name screen
            DrawText("Student Life Simulator", 220, 150, 40, DARKPURPLE);
            DrawText("Welcome to your Student life", 300, 230, 25, DARKBLUE);
            DrawText("Enter your Name", 350, 320, 25, BLACK);

            DrawRectangle(300, 370, 400, 55, YELLOW);
            DrawRectangleLines(300, 370, 400, 55, DARKBLUE);
            DrawText(PlayerName.c_str(), 315, 385, 25, BLACK);

            // typing: GetCharPressed gives one typed character at a time (0 when there are none left)
            int key = GetCharPressed();
            while (key > 0) {
                if (key >= 32 && key <= 125 && PlayerName.length() < 18) PlayerName += (char)key;
                key = GetCharPressed();
            }
            if (IsKeyPressed(KEY_BACKSPACE) && !PlayerName.empty()) PlayerName.pop_back();
            if (IsKeyPressed(KEY_ENTER) && !PlayerName.empty()) gamestarted = true;

            DrawText("Press Enter to Start", 355, 480, 22, DARKGREEN);
        }

        else if (!gamefinished) {
            // final quiz screens
            if (finalquiz) {
                if (quizStep == 0) {
                    DrawText("FINAL QUIZ!", 360, 150, 50, RED);
                    DrawText("Day 15: 5 programming questions. Press 1, 2 or 3.", 200, 250, 25, DARKPURPLE);
                    DrawText(TextFormat("Your studying gives you +%d bonus points", quizBonus), 200, 300, 25, DARKGREEN);
                    DrawText("Press Enter to Start", 340, 400, 25, DARKPURPLE);
                }
                else if (quizStep == 1) {
                    DrawText(TextFormat("Question %d of 5", quizQ + 1), 350, 150, 40, DARKPURPLE);
                    DrawText(quizQuestions[quizQ].c_str(), 150, 250, 30, DARKPURPLE);
                    for (int i = 0; i < 3; i++)
                        DrawText(TextFormat("%d. %s", i + 1, quizOptions[quizQ][i].c_str()), 300, 320 + i * 40, 25, DARKPURPLE);
                }
                else {
                    DrawText("Quiz finished!", 330, 150, 45, DARKPURPLE);
                    DrawText(TextFormat("Correct answers: %d / 5", quizScore), 330, 250, 25, DARKBLUE);
                    DrawText(TextFormat("Study bonus: +%d", quizBonus), 330, 290, 25, DARKGREEN);
                    DrawText(TextFormat("Your grade: %s", grades[quizTotal]), 330, 350, 40, MAROON);
                    DrawText("Press Enter to continue", 330, 430, 25, DARKPURPLE);
                }
            }

            // pizza shop scene
            else if (workstarted) {
                DrawRectangle(0, 0, 1000, 700, BEIGE);//walls
                DrawRectangle(0, 535, 1000, 15, DARKBROWN);

                DrawRectangleRounded(Rectangle{ 350,30,300,90 }, 0.2, 10, RED);//sign
                DrawRectangleLinesEx(Rectangle{ 350,30,300,90 }, 5, GOLD);
                DrawText("Pizza Palace", 385, 58, 30, WHITE);

                DrawRectangle(760, 120, 190, 140, DARKBROWN);//menu board
                DrawText("MENU", 810, 130, 25, WHITE);
                for (int i = 0; i < 3; i++)
                    DrawText(TextFormat("%s %d$", pizzaNames[i], pizzaPrice[i]), 775, 165 + i * 30, 18, WHITE);

                // the two booths look the same, only x changes, so one loop
                for (int x = 300; x <= 550; x += 250) {
                    DrawRectangleRounded(Rectangle{ (float)x, 190, 180, 100 }, 0.2, 10, RED);
                    DrawRectangle(x + 15, 205, 150, 65, Color{ 225, 155, 150, 255 });
                    DrawLine(x + 65, 210, x + 65, 265, MAROON);
                    DrawLine(x + 115, 210, x + 115, 265, MAROON);
                    DrawRectangle(x, 280, 180, 15, DARKBROWN);
                }

                DrawRectangle(100, 400, 800, 150, Color{ 165,65,255 });//counter
                DrawRectangle(100, 390, 800, 15, DARKBROWN);//counter top
                DrawRectangleRounded(Rectangle{ 750,330,100,60 }, 0.2, 10, DARKGRAY);
                DrawRectangle(765, 340, 70, 25, LIGHTGRAY);//cash register
                DrawText("Cash", 780, 345, 15, BLACK);

                // checkered floor: the colour depends on whether (x + y) / 50 is even or odd
                DrawRectangle(0, 550, 1000, 150, LIGHTGRAY);
                for (int x = 0; x < 1000; x += 50)
                    for (int y = 550; y < 700; y += 50)
                        DrawRectangle(x, y, 50, 50, ((x + y - 550) / 50) % 2 == 0 ? Color{ 245,230,205,255 } : Color{ 160,55,55,255 });

                DrawRectangleRounded(Rectangle{ 50,200,180,190 }, 0.2, 10, DARKGRAY);//oven
                DrawRectangleRounded(Rectangle{ 75,225,130,130 }, 0.2, 10, RED);
                DrawCircle(140, 290, 45, ORANGE);
                DrawText("Pizza Oven", 65, 365, 20, WHITE);

                if (!pizzaserved) {
                    // current customer
                    if (pizzaOrder > 0) {
                        // bar shrinks as the timer runs down
                        float w = 350 * orderTimer / (6.0f - customer * 0.5f);
                        if (w < 0) w = 0;
                        if (w > 350) w = 350;
                        DrawRectangle(300, 303, 350, 12, LIGHTGRAY);
                        DrawRectangle(300, 303, (int)w, 12, orderTimer > 2 ? GREEN : RED);

                        DrawRectangleRounded(Rectangle{ 300, 320, 350, 65 }, 0.2, 10, DARKBROWN);
                        DrawText(TextFormat("CUSTOMER %d of 5 ORDERS:", customer), 320, 328, 18, WHITE);
                        DrawText(TextFormat("%s Pizza", pizzaNames[pizzaOrder - 1]), 320, 350, 22, GOLD);
                        DrawCircle(690, 352, 28, BROWN);
                        DrawCircle(690, 352, 24, GOLD);
                    }
                    // answer buttons on the counter
                    for (int i = 0; i < 3; i++) {
                        DrawRectangleRounded(Rectangle{ 120.0f + i * 260, 420, 240, 55 }, 0.2, 8, PINK);
                        DrawText(TextFormat("%d. %s $%d", i + 1, pizzaNames[i], pizzaPrice[i]), 135 + i * 260, 438, 20, DARKPURPLE);
                    }
                    DrawText(pizzaMessage.c_str(), 120, 495, 25, WHITE);
                    DrawText(TextFormat("Streak: %d   Earned: $%d", streak, earned), 500, 495, 20, WHITE);
                }
                else {
                    // shift is over
                    DrawRectangleRounded(Rectangle{ 250, 140, 500, 250 }, 0.1, 10, DARKBROWN);
                    DrawText("Shift finished!", 300, 160, 35, GOLD);
                    DrawText(TextFormat("Correct orders: %d / 5", correctOrders), 300, 220, 25, WHITE);
                    DrawText(TextFormat("You earned: $%d", earned), 300, 260, 25, WHITE);
                    if (correctOrders == 5) DrawText("PERFECT SHIFT! +$5 bonus", 300, 300, 25, GOLD);
                    DrawText("Press Enter to finish Work", 300, 345, 22, GREEN);
                }
            }

            // bedroom scene
            else if (reststarted) {
                DrawRectangle(0, 0, 1000, 550, Color{ 220,205,235,255 });
                DrawRectangle(0, 550, 1000, 150, Color{ 190,160,180,255 });
                DrawRectangle(0, 535, 1000, 15, Color{ 130,100,130,255 });
                DrawRectangle(700, 90, 220, 190, DARKBROWN);//window
                DrawRectangle(710, 100, 200, 170, Color{ 170,210,235,255 });
                DrawRectangle(805, 100, 10, 170, DARKBROWN);
                DrawRectangle(710, 180, 200, 10, DARKBROWN);
                DrawRectangle(680, 80, 30, 210, Color{ 180,130,190,255 });
                DrawRectangle(920, 80, 30, 210, Color{ 180,130,190,255 });
                // bed
                DrawRectangleRounded(Rectangle{ 180, 390, 430, 170 }, 0.08, 10, DARKBROWN);
                DrawRectangleRounded(Rectangle{ 190, 365, 410, 150 }, 0.08, 10, Color{ 245, 230, 235, 255 });
                DrawRectangleRounded(Rectangle{ 170, 330, 30, 220 }, 0.2, 10, Color{ 130, 90, 120, 255 });
                DrawRectangleRounded(Rectangle{ 220, 380, 110, 65 }, 0.3, 10, WHITE);
                DrawRectangleRounded(Rectangle{ 340, 420, 250, 90 }, 0.15, 10, Color{ 190, 150, 210, 255 });//blanket
                // table
                DrawRectangle(630, 430, 100, 110, Color{ 125, 85, 75, 255 });
                DrawRectangle(615, 420, 130, 15, Color{ 100, 65, 60, 255 });
                DrawRectangle(645, 455, 70, 35, Color{ 160, 115, 100, 255 });//drawer
                DrawCircle(680, 472, 4, GOLD);
                // lamp
                DrawRectangle(670, 400, 25, 20, DARKBROWN);
                DrawTriangle(Vector2{ 650, 400 }, Vector2{ 715, 400 }, Vector2{ 682, 350 }, Color{ 245, 205, 120, 255 });
                DrawCircle(682, 395, 5, YELLOW);

                if (!morningMessage) {
                    DrawText("Time to sleep!", 350, 590, 30, DARKPURPLE);
                    DrawText("Press ENTER to sleep", 335, 630, 22, DARKPURPLE);
                }
                else {
                    DrawText("Good Morning!", 350, 590, 35, DARKPURPLE);
                    DrawText("A new day awaits!", 350, 635, 25, DARKPURPLE);
                    DrawText("Press ENTER to continue", 320, 665, 20, DARKPURPLE);
                }
            }

            // cafe scene
            else if (socialisingstarted) {
                DrawRectangle(0, 0, 1000, 550, Color{ 235, 215, 195, 255 });
                DrawRectangle(0, 550, 1000, 150, Color{ 175, 135, 115, 255 });
                DrawRectangle(0, 535, 1000, 15, Color{ 115, 80, 70, 255 });
                DrawRectangle(80, 70, 300, 230, DARKBROWN);//window
                DrawRectangle(90, 80, 280, 210, Color{ 175, 215, 230, 255 });
                DrawRectangle(225, 80, 10, 210, DARKBROWN);
                DrawRectangle(90, 180, 280, 10, DARKBROWN);
                DrawRectangle(65, 60, 30, 250, Color{ 190, 115, 135, 255 });//curtains
                DrawRectangle(370, 60, 30, 250, Color{ 190, 115, 135, 255 });
                DrawRectangle(650, 300, 300, 220, Color{ 145, 90, 70, 255 });//counter
                DrawRectangle(630, 285, 340, 25, Color{ 105, 65, 55, 255 });
                DrawRectangleRounded(Rectangle{ 720, 200, 100, 85 }, 0.15, 8, DARKGRAY);//coffee machine
                DrawRectangle(735, 215, 70, 35, LIGHTGRAY);
                DrawCircle(770, 260, 8, RED);
                DrawRectangleRounded(Rectangle{ 680, 100, 240, 75 }, 0.15, 8, Color{ 130, 80, 65, 255 });//sign
                DrawText("Student Cafe", 700, 122, 28, WHITE);
                DrawRectangleRounded(Rectangle{ 180, 410, 300, 25 }, 0.3, 8, Color{ 115, 70, 55, 255 });//table
                DrawRectangle(205, 430, 18, 100, DARKBROWN);
                DrawRectangle(435, 430, 18, 100, DARKBROWN);

                // two chairs, same idea as the booths
                for (int x = 100; x <= 495; x += 395)
                    DrawRectangleRounded(Rectangle{ (float)x, 390, 65, 110 }, 0.2, 8, Color{ 190, 120, 140, 255 });

                // two coffee cups
                for (int x = 250; x <= 370; x += 120) {
                    DrawRectangleRounded(Rectangle{ (float)x, 370, 35, 40 }, 0.2, 6, WHITE);
                    DrawRectangle(x + 35, 380, 10, 15, WHITE);
                    DrawCircle(x + 17, 365, 5, LIGHTGRAY);
                }

                // the two friends. fx = x position of the middle of each one
                int fx[2] = { 130, 525 };
                Color shirt[2] = { Color{ 120, 150, 200, 255 }, Color{ 180, 120, 160, 255 } };
                for (int i = 0; i < 2; i++) {
                    DrawRectangleRounded(Rectangle{ fx[i] - 30.0f, 350, 60, 100 }, 0.3, 8, shirt[i]);
                    DrawCircle(fx[i], 345, 28, Color{ 230, 180, 145, 255 });
                    DrawCircle(fx[i] - 8, 345, 3, BLACK);
                    DrawCircle(fx[i] + 8, 345, 3, BLACK);
                    DrawLine(fx[i] - 5, 358, fx[i] + 5, 358, DARKBROWN);
                }

                if (!socialisingDone) {
                    DrawRectangleRounded(Rectangle{ 600,430,350,55 }, 0.2, 8, PINK);
                    DrawText("1.Have a Matcha(-10 Money)", 620, 445, 20, DARKPURPLE);
                    DrawRectangleRounded(Rectangle{ 600,500,350,55 }, 0.2, 8, PINK);
                    DrawText("2.HangOut with Friends", 620, 515, 20, DARKPURPLE);
                }
                else {
                    if (socialchoice == 1) DrawText("The matcha was amazing", 600, 440, 22, DARKPURPLE);
                    else DrawText("You had fun with FRiends", 570, 440, 22, DARKPURPLE);
                    DrawText("Press Enter to Finish", 620, 500, 22, DARKPURPLE);
                }
            }

            // surprise test screens
            else if (surprisetestactive) {
                if (!teststarted) {
                    DrawText("Surprise Test!", 350, 200, 40, RED);
                    DrawText("Get ready to test your Knowledge!", 250, 270, 25, DARKPURPLE);
                    DrawText("Press Enter to Continue", 350, 350, 25, DARKPURPLE);
                }
                else {
                    DrawText(TextFormat("Question %d", testquestion), 350, 200, 40, DARKPURPLE);
                    DrawText(testQ[testquestion - 1].c_str(), 150, 270, 30, DARKPURPLE);
                    for (int i = 0; i < 3; i++)
                        DrawText(TextFormat("%d. %s", i + 1, testOpt[testquestion - 1][i].c_str()), 250, 350 + i * 40, 25, DARKPURPLE);
                }
            }

            // study screens
            else if (studyfinished && questionIndex >= 10) {
                DrawText("You have completed all your questions", 180, 300, 25, DARKPURPLE);
                DrawText("Press Enter to continue ", 300, 380, 25, DARKPURPLE);
            }
            else if (studyfinished) {
                DrawText("Study session Complete!", 250, 200, 35, DARKPURPLE);
                DrawText(TextFormat("Correct Answers: %d/2", studyscore), 300, 300, 25, DARKPURPLE);
                DrawText("Press Enter to Continue", 300, 380, 25, DARKPURPLE);
            }
            else if (studystarted && studyquestion == 0) {
                DrawText("Study Time!", 350, 150, 40, DARKPURPLE);
                DrawText("Press Enter to Begin your session", 250, 300, 25, DARKPURPLE);
            }
            else if (studystarted) {
                int q = questionIndex + studyquestion - 1;
                DrawText(studyQuestions[q].c_str(), 100, 250, 30, DARKPURPLE);
                for (int i = 0; i < 3; i++)
                    DrawText(TextFormat("%d. %s", i + 1, studyOptions[q][i].c_str()), 300, 320 + i * 40, 25, DARKPURPLE);
            }

            // main menu
            else {
                // avatar
                DrawCircle(500, 250, 65, skin);
                DrawCircle(500, 205, 65, DARKPURPLE);
                DrawRectangle(435, 205, 130, 45, skin);
                DrawCircle(480, 235, 5, BLACK);//eyes
                DrawCircle(520, 235, 5, BLACK);
                if (player.stress < 50) {
                    DrawLine(485, 275, 500, 283, BLACK);//smile
                    DrawLine(500, 283, 515, 275, BLACK);
                }
                else {
                    DrawLine(485, 283, 500, 275, BLACK);//frown
                    DrawLine(500, 275, 515, 283, BLACK);
                }
                DrawRectangle(485, 310, 30, 25, skin);//neck
                DrawRectangleRounded(Rectangle{ 445, 330, 110, 130 }, 0.3, 10, PINK);//shirt
                DrawLineEx(Vector2{ 450, 350 }, Vector2{ 420, 420 }, 18, skin);//arms
                DrawLineEx(Vector2{ 550, 350 }, Vector2{ 590, 420 }, 18, skin);

                DrawText("Good morning!", 350, 200, 40, DARKBLUE);
                DrawText(PlayerName.c_str(), 400, 270, 30, DARKBLUE);
                DrawText(TextFormat("Day %d of 15", CurrentDay), 400, 330, 25, DARKGREEN);

                // stats list
                int stats[5] = { player.money, player.energy, player.stress, player.knowledge, player.socialising };
                for (int i = 0; i < 5; i++)
                    DrawText(TextFormat("%s: %d", labels[i], stats[i]), 100, 420 + i * 40, 25, DARKPURPLE);

                // menu: shows what you picked once the activity is done
                DrawText(activitychosen ? TextFormat("You selected: %s!", names[selectactivity - 1])
                    : "Choose your activity:", 600, 400, 25, DARKPURPLE);
                for (int i = 0; i < 4; i++) {
                    DrawRectangle(600, 440 + i * 55, 250, 45, PINK);
                    DrawText(TextFormat("%d. %s", i + 1, names[i]), 620, 450 + i * 55, 20, DARKPURPLE);
                }
                if (activitychosen) {
                    DrawRectangle(600, 660, 250, 35, DARKPURPLE);
                    DrawText("Press N for Next Day", 625, 668, 20, RAYWHITE);
                }
                DrawText("F11: full screen", 10, 670, 18, GRAY);
            }
        }

        // last screen
        else {
            int stats[5] = { player.money, player.energy, player.stress, player.knowledge, player.socialising };
            DrawText("Congratulations!", 350, 100, 40, DARKPURPLE);
            DrawText(TextFormat("Well Done %s!", PlayerName.c_str()), 350, 160, 30, DARKBLUE);
            DrawText("You completed 15 Days!", 350, 210, 25, DARKBLUE);
            for (int i = 0; i < 5; i++)
                DrawText(TextFormat("Final %s: %d", labels[i], stats[i]), 350, 280 + i * 40, 25, DARKPURPLE);
            DrawText(TextFormat("Final Quiz Grade: %s", grades[quizTotal]), 350, 475, 25, DARKGREEN);
            DrawText("Press R to Play Again", 350, 520, 25, DARKGREEN);
        }

        EndTextureMode();

        // stretch the canvas to the window. scale is the smaller of the two ratios
        // so the picture keeps its shape (black bars if the screen has another shape)
        BeginDrawing();
        ClearBackground(BLACK);
        float sx = GetScreenWidth() / 1000.0f;
        float sy = GetScreenHeight() / 700.0f;
        float scale = (sx < sy) ? sx : sy;
        // the canvas comes out upside down, so the source height is negative
        DrawTexturePro(canvas.texture, Rectangle{ 0, 0, 1000, -700 },
            Rectangle{ (GetScreenWidth() - 1000 * scale) / 2, (GetScreenHeight() - 700 * scale) / 2, 1000 * scale, 700 * scale },
            Vector2{ 0, 0 }, 0, WHITE);
        EndDrawing();
    }

    UnloadRenderTexture(canvas);
    CloseWindow();
    return 0;
}