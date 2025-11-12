#define _CRT_SECURE_NO_WARNINGS
#include <stdio.h>
#include <windows.h>
#include <stralign.h>
#include <stdlib.h>
#include <math.h>

#define pause system("pause > nul")//멈추기 디버깅용
#define cls system("cls") //화면 지우기
#define Map_X_Max 102 //맵 x축 최대크기 사실상 50
#define Map_Y_Max 44 //맵 y축 최대크기 사실상 42
#define EXP 1059860 

void gotoxy(int x, int y); //커서를 원하는 위치로 이동
void SetColor(int txt, int bg); //텍스트 색,배경 색
void CursorView(char show); //커서 깜빡임
void Quit(); //종료
void StartGame(); //시작화면
void Screen();//테두리 출력
void SetValue(); //맵 초기화
void EditMap(int x1, int y1, int x2, int y2, char value, int txt, int bg); //맵 수정
void DrawMap(); //맵 그리기
void UpdateGame(); //게임 업데이트
void Animation(int Number);//맵
void StartSetting();//시작 포켓몬
void PoketMon(int Name,int startX,int startY,int flip);//포켓몬 그리기
void EnemySpawn(); //적 소환
void BattlePoketMon(int n); // 현재 출전중인 포켓몬 
void BattleUI(); //전반적인 화면 UI
void Battle(); //배틀 조종창
void Reward(); //승리 보상 고르기 & 다음 으로 넘기기
void PoketChange(); //출전중인 포켓몬 변경 & 출전중인 포켓몬 정보값 대입
void LogReset(); //로그 자리 지우기
void Monsterball(); //포켓몬볼 던지기
void Fight(); //싸우기 선택
void Run(); //상태보기
void enemyTurn(); //상대 턴
void Damage(char name,char type,int atk); // 데미지 계산
int Typechange(char type[10]); //타입을 숫자에 맞게 변환
void change(); // 정보값 교환


enum color { BLACK, DARK_BLUE, DARK_GREEN, DARK_SKYBLUE, DARK_RED, DARK_VOILET, DAKR_YELLOW, DARK_GRAY, GRAY, BLUE, GREEN, SKYBLUE, RED, VIOLET, YELLOW, WHITE };
char mapData[Map_X_Max][Map_Y_Max];
char mapTxtData[Map_X_Max][Map_Y_Max];
char mapBgData[Map_X_Max][Map_Y_Max];
int tick = 75; //기본 틱
float epsilon = 1e-6; // 허용 오차
int Map = 1; //스테이지 진행도 & 진행도에 따른 출몰적 스탯값 조정
char MapName[10] = "마을"; //지역: 출몰하는 포켓몬이 다름
int waiting = 0; //기다림
int isBattle = 0; // 배틀중인지 판단
int No = 0; //현재 출전한 포켓몬 번호
int myTurn = 1; //나의 턴 1 상대턴 0
int run = 0; //도망

float typeChart[18][18] = { //상성별 공격력 계수
    //            NOR   FIR   WAT   ELE   GRA   ICE   FIG   POI   GRO   FLY   PSY   BUG   ROC   GHO   DRA   DAR   STL   FAI
    /* Normal  */ {1.0,  1.0,  1.0,  1.0,  1.0,  1.0,  1.0,  1.0,  1.0,  1.0,  1.0,  1.0,  0.5,  0.0,  1.0,  1.0,  0.5,  1.0},
    /* Fire    */ {1.0,  0.5,  0.5,  1.0,  2.0,  2.0,  1.0,  1.0,  1.0,  1.0,  1.0,  2.0,  0.5,  1.0,  0.5,  1.0,  2.0,  1.0},
    /* Water   */ {1.0,  2.0,  0.5,  1.0,  0.5,  1.0,  1.0,  1.0,  2.0,  1.0,  1.0,  1.0,  2.0,  1.0,  0.5,  1.0,  1.0,  1.0},
    /* Electric*/ {1.0,  1.0,  2.0,  0.5,  0.5,  1.0,  1.0,  1.0,  0.0,  2.0,  1.0,  1.0,  1.0,  1.0,  0.5,  1.0,  1.0,  1.0},
    /* Grass   */ {1.0,  0.5,  2.0,  1.0,  0.5,  1.0,  1.0,  0.5,  2.0,  0.5,  1.0,  0.5,  2.0,  1.0,  0.5,  1.0,  0.5,  1.0},
    /* Ice     */ {1.0,  0.5,  0.5,  1.0,  2.0,  0.5,  1.0,  1.0,  2.0,  2.0,  1.0,  1.0,  1.0,  1.0,  2.0,  1.0,  0.5,  1.0},
    /* Fighting*/ {2.0,  1.0,  1.0,  1.0,  1.0,  2.0,  1.0,  0.5,  1.0,  0.5,  0.5,  0.5,  2.0,  0.0,  1.0,  2.0,  2.0,  0.5},
    /* Poison  */ {1.0,  1.0,  1.0,  1.0,  2.0,  1.0,  1.0,  0.5,  0.5,  1.0,  1.0,  1.0,  0.5,  0.5,  1.0,  1.0,  0.0,  2.0},
    /* Ground  */ {1.0,  2.0,  1.0,  2.0,  0.5,  1.0,  1.0,  2.0,  1.0,  0.0,  1.0,  0.5,  2.0,  1.0,  1.0,  1.0,  2.0,  1.0},
    /* Flying  */ {1.0,  1.0,  1.0,  0.5,  2.0,  1.0,  2.0,  1.0,  1.0,  1.0,  1.0,  2.0,  0.5,  1.0,  1.0,  1.0,  0.5,  1.0},
    /* Psychic */ {1.0,  1.0,  1.0,  1.0,  1.0,  1.0,  2.0,  2.0,  1.0,  1.0,  0.5,  1.0,  1.0,  1.0,  1.0,  0.0,  0.5,  1.0},
    /* Bug     */ {1.0,  0.5,  1.0,  1.0,  2.0,  1.0,  0.5,  0.5,  1.0,  0.5,  2.0,  1.0,  1.0,  0.5,  1.0,  2.0,  0.5,  0.5},
    /* Rock    */ {1.0,  2.0,  1.0,  1.0,  1.0,  2.0,  0.5,  1.0,  0.5,  2.0,  1.0,  2.0,  1.0,  1.0,  1.0,  1.0,  0.5,  1.0},
    /* Ghost   */ {0.0,  1.0,  1.0,  1.0,  1.0,  1.0,  1.0,  1.0,  1.0,  1.0,  2.0,  1.0,  1.0,  2.0,  1.0,  0.5,  1.0,  1.0},
    /* Dragon  */ {1.0,  1.0,  1.0,  1.0,  1.0,  1.0,  1.0,  1.0,  1.0,  1.0,  1.0,  1.0,  1.0,  1.0,  2.0,  1.0,  0.5,  0.0},
    /* Dark    */ {1.0,  1.0,  1.0,  1.0,  1.0,  1.0,  0.5,  1.0,  1.0,  1.0,  2.0,  1.0,  1.0,  2.0,  1.0,  0.5,  1.0,  0.5},
    /* Steel   */ {1.0,  0.5,  0.5,  0.5,  1.0,  2.0,  1.0,  1.0,  1.0,  1.0,  1.0,  1.0,  2.0,  1.0,  1.0,  1.0,  0.5,  2.0},
    /* Fairy   */ {1.0,  0.5,  1.0,  1.0,  1.0,  1.0,  2.0,  0.5,  1.0,  1.0,  1.0,  1.0,  1.0,  1.0,  2.0,  2.0,  0.5,  1.0}
};


struct Ball {
    int Poketball;
    int Superball;
    int Highperball;
    int Logball;
    int Masterball;
}ball = { 0, 0, 0, 0, 0 };

struct SKILL {
    char SK_CHAR[2][10];
    int SK_INT[2];
};

struct POKETMON0 {
    struct SKILL sk1;
    struct SKILL sk2;
    struct SKILL sk3;
    struct SKILL sk4;
    char CHAR[2][10];
    int INT[9];
    int IndividualValue;
    int Level;
    int LevelBar[2];
}poketmon0;

struct POKETMON1 {
    struct SKILL sk1;
    struct SKILL sk2;
    struct SKILL sk3;
    struct SKILL sk4;
    char CHAR[2][10];
    int INT[9];
    int IndividualValue;
    int Level;
    int LevelBar[2];
}poketmon1;

struct POKETMON2 {
    struct SKILL sk1;
    struct SKILL sk2;
    struct SKILL sk3;
    struct SKILL sk4;
    char CHAR[2][10];
    int INT[9];
    int IndividualValue;
    int Level;
    int LevelBar[2];
}poketmon2;

struct POKETMON3 {
    struct SKILL sk1;
    struct SKILL sk2;
    struct SKILL sk3;
    struct SKILL sk4;
    char CHAR[2][10];
    int INT[9];
    int IndividualValue;
    int Level;
    int LevelBar[2];
}poketmon3;

struct POKETMON4 { //임시 
    struct SKILL sk1;
    struct SKILL sk2;
    struct SKILL sk3;
    struct SKILL sk4;
    char CHAR[2][10];
    int INT[9];
    int No2;
    int IndividualValue;
    int Level;
    int LevelBar[2];
}poketmon4;

struct ENEMY {
    struct SKILL sk1;
    struct SKILL sk2;
    struct SKILL sk3;
    struct SKILL sk4;
    char CHAR[2][10];
    int INT[9];
    int IndividualValue;
    int Level;
    int LevelBar[2];
}enemy;

typedef struct {
    char name[10];
} PLAYER;

int main() {
    StartGame();
    while (1) {
        Sleep(tick);
        if (tick > 30) {
            UpdateGame();
        }

        else
            break;
    }
    return 0;
}

void UpdateGame() {
    if (isBattle == 0) {
        EnemySpawn();
        BattlePoketMon(No);
        Animation(0);
        gotoxy(1, 31); printf("앗! 당신은 야생의 %s를 만났다.", enemy.CHAR[0]);
        isBattle = 1;
        Sleep(tick);
        myTurn = 1;
    }
    else if (isBattle == 1) {
        gotoxy(1, 30); printf(" ■ ■ ■ ■ ■ ■ ■ ■ ■ ■ ■ ■ ■ ■ ■ ■ ■ ■ ■ ■ ■ ■ ■ ■ ■ ■ ■ ■ ■ ■ ■ ■ ■ ■ ■ ■ ■ ■ ■ ■ ■ ■ ■ ■ ■ ■ ■ ■ ■");
        for (int i = 31; i < 44; i++) {
            gotoxy(70, i); printf("■");
        }
        if (myTurn == 1) {
            BattleUI();
            Battle();
        }
        else if (myTurn == 0) {
            enemyTurn();
        }
    }
}

void EnemySpawn(){
    int line = 0;
    EditMap(50, 8, 98, 27, ' ', 15, 0);
    srand((unsigned int)time(NULL));
    if (strcmp(MapName,"마을") == 0) {
        line = rand() % 3 + 4;
    }
    else if (strcmp(MapName, "평야") == 0) {
        line = rand() % 3 + 6;
    }
    FILE* file = fopen("poketmonData.txt", "r");
    char buffer[256];
    int currentLine = 0;
    while (fgets(buffer, sizeof(buffer), file)) {
        currentLine++;
        if (currentLine == line) {
            sscanf(buffer,
                "%s %s %s %s %s %s %s %s %s %s %d %d %d %d %d %d %d %d %d %d %d %d %d %d %d %d %d",
                enemy.CHAR[0] , enemy.CHAR[1],
                enemy.sk1.SK_CHAR[0], enemy.sk1.SK_CHAR[1],
                enemy.sk2.SK_CHAR[0], enemy.sk2.SK_CHAR[1],
                enemy.sk3.SK_CHAR[0], enemy.sk3.SK_CHAR[1],
                enemy.sk4.SK_CHAR[0], enemy.sk4.SK_CHAR[1],
                &enemy.INT[0], &enemy.INT[1], &enemy.INT[2], &enemy.INT[3],
                &enemy.INT[4], &enemy.INT[5], &enemy.INT[6], &enemy.INT[7], &enemy.INT[8],
                &enemy.sk1.SK_INT[0], &enemy.sk1.SK_INT[1],
                &enemy.sk2.SK_INT[0], &enemy.sk2.SK_INT[1],
                &enemy.sk3.SK_INT[0], &enemy.sk3.SK_INT[1],
                &enemy.sk4.SK_INT[0], &enemy.sk4.SK_INT[1]);
            break;
        }
    }
    fclose(file);
    enemy.Level = Map + 4;
    enemy.LevelBar[0] = 0;
    enemy.LevelBar[1] = (int)(((6 / 5) * enemy.Level * enemy.Level * enemy.Level) - (15 * enemy.Level * enemy.Level) + (100 * enemy.Level) - 140);
    enemy.IndividualValue = 10;
    enemy.INT[2] = (int)(((2 * enemy.INT[2] + enemy.IndividualValue + 31.5 + 100) * (enemy.Level  / 100.0)) + 10);
    enemy.INT[1] = enemy.INT[2];
    for (int i = 3; i < 8; i++) {
        enemy.INT[i] = (int)((2 * enemy.INT[i] + enemy.IndividualValue + 31.5) * (enemy.Level / 90.0) + 5);
    }
    PoketMon(enemy.INT[0], 58, 11, 0);
}

void Reward() {
    poketmon1.Level += 1;
    poketmon2.Level += 1;
    poketmon3.Level += 1;
    poketmon1.INT[1] = (int)(((2 * poketmon1.INT[1] + poketmon1.IndividualValue + 31.5 + 100) * (poketmon1.Level / 80.0) ) + 10);
    poketmon1.INT[2] = poketmon1.INT[1];
    for (int i = 3; i < 8; i++) {
        poketmon1.INT[i] = (int)((2 * poketmon1.INT[i] + poketmon1.IndividualValue + 31.5) * (poketmon1.Level / 30.0) + 5);
    }
    poketmon2.INT[2] = (int)(((2 * poketmon2.INT[2] + poketmon2.IndividualValue + 31.5 + 100) * (poketmon2.Level / 30.0)) + 10);
    for (int i = 3; i < 8; i++) {
        poketmon2.INT[i] = (int)((2 * poketmon2.INT[i] + poketmon2.IndividualValue + 31.5) * (poketmon2.Level / 30.0) + 5);
    }
    poketmon2.INT[2] = poketmon2.INT[1];
    poketmon3.INT[2] = (int)(((2 * poketmon3.INT[2] + poketmon3.IndividualValue + 31.5 + 100) * (poketmon3.Level / 30.0)) + 10);
    for (int i = 3; i < 8; i++) {
        poketmon3.INT[i] = (int)((2 * poketmon3.INT[i] + poketmon3.IndividualValue + 31.5) * (poketmon3.Level / 30.0) + 5);
    }
    poketmon3.INT[2] = poketmon3.INT[1];
    Sleep(tick);
    myTurn = 1;
    isBattle = 0;
    Map += 1;
    switch (Map) {
    case 11:
        strcpy(MapName, "평야");
        break;
    }
}

void Animation(int number) {
    switch (number) {
    case 0:
        PoketMon(poketmon0.INT[0], 2, 11, 1);
        break;
    }
}

void BattlePoketMon(int n) {
    switch (n)
    {
    case 0:
        for (int i = 0; i < 8; i++) {
            poketmon0.INT[i] = poketmon1.INT[i];
        }
        for (int i = 0; i < 2; i++) {
            strcpy(poketmon0.CHAR[i] , poketmon1.CHAR[i]);
            poketmon0.INT[i] = poketmon1.INT[i];
            strcpy(poketmon0.sk1.SK_CHAR[i] , poketmon1.sk1.SK_CHAR[i]);
            strcpy(poketmon0.sk2.SK_CHAR[i] , poketmon1.sk2.SK_CHAR[i]);
            strcpy(poketmon0.sk3.SK_CHAR[i] , poketmon1.sk3.SK_CHAR[i]);
            strcpy(poketmon0.sk4.SK_CHAR[i] , poketmon1.sk4.SK_CHAR[i]);
            poketmon0.sk1.SK_INT[i] = poketmon1.sk1.SK_INT[i];
            poketmon0.sk2.SK_INT[i] = poketmon1.sk2.SK_INT[i];
            poketmon0.sk3.SK_INT[i] = poketmon1.sk3.SK_INT[i];
            poketmon0.sk4.SK_INT[i] = poketmon1.sk4.SK_INT[i];
        }
        poketmon0.IndividualValue = poketmon1.IndividualValue;
        poketmon0.Level = poketmon1.Level;
        poketmon0.LevelBar[0] = poketmon1.LevelBar[0];
        poketmon0.LevelBar[1] = poketmon1.LevelBar[1];
        break;
    case 1:
        for (int i = 0; i < 8; i++) {
            poketmon0.INT[i] = poketmon2.INT[i];
        }
        for (int i = 0; i < 2; i++) {
            strcpy(poketmon0.CHAR[i] , poketmon2.CHAR[i]);
            poketmon0.INT[i] = poketmon2.INT[i];
            strcpy(poketmon0.sk1.SK_CHAR[i] , poketmon2.sk1.SK_CHAR[i]);
            strcpy(poketmon0.sk2.SK_CHAR[i] , poketmon2.sk2.SK_CHAR[i]);
            strcpy(poketmon0.sk3.SK_CHAR[i] , poketmon2.sk3.SK_CHAR[i]);
            poketmon0.sk1.SK_INT[i] = poketmon2.sk1.SK_INT[i];
            poketmon0.sk2.SK_INT[i] = poketmon2.sk2.SK_INT[i];
            poketmon0.sk3.SK_INT[i] = poketmon2.sk3.SK_INT[i];
            poketmon0.sk4.SK_INT[i] = poketmon2.sk4.SK_INT[i];
        }
        poketmon0.IndividualValue = poketmon2.IndividualValue;
        poketmon0.Level = poketmon2.Level;
        poketmon0.LevelBar[0] = poketmon2.LevelBar[0];
        poketmon0.LevelBar[1] = poketmon2.LevelBar[1];
        break;
    case 2:
        for (int i = 0; i < 8; i++) {
            poketmon0.INT[i] = poketmon3.INT[i];
        }
        for (int i = 0; i < 2; i++) {
            strcpy(poketmon0.CHAR[i] , poketmon3.CHAR[i]);
            poketmon0.INT[i] = poketmon3.INT[i];
            strcpy(poketmon0.sk1.SK_CHAR[i] , poketmon3.sk1.SK_CHAR[i]);
            strcpy(poketmon0.sk2.SK_CHAR[i] , poketmon3.sk2.SK_CHAR[i]);
            strcpy(poketmon0.sk3.SK_CHAR[i] , poketmon3.sk3.SK_CHAR[i]);
            strcpy(poketmon0.sk4.SK_CHAR[i] , poketmon3.sk4.SK_CHAR[i]);
            poketmon0.sk1.SK_INT[i] = poketmon3.sk1.SK_INT[i];
            poketmon0.sk2.SK_INT[i] = poketmon3.sk2.SK_INT[i];
            poketmon0.sk3.SK_INT[i] = poketmon3.sk3.SK_INT[i];
            poketmon0.sk4.SK_INT[i] = poketmon3.sk4.SK_INT[i];
        }
        poketmon0.IndividualValue = poketmon3.IndividualValue;
        poketmon0.Level = poketmon3.Level;
        poketmon0.LevelBar[0] = poketmon3.LevelBar[0];
        poketmon0.LevelBar[1] = poketmon3.LevelBar[1];
        break;
    default:
        break;
    }
}

void BattleUI() {
    int b = 0;
    gotoxy(2, 1); printf("%s - %d", MapName, Map);
    gotoxy(10, 5); printf("■ ■ ■ ■ ■ ■ ■ ■ ■ ■ ■ ■");
    gotoxy(10, 6); printf("■                     ■");
    gotoxy(10, 7); printf("■ ■ ■ ■ ■ ■ ■ ■ ■ ■ ■ ■");
    SetColor(0, 12);
    for (int i = 12; i < 31; i++) {
        b += 1;
        if ((float)poketmon0.INT[2] > ((float)poketmon0.INT[1] / 20) * b)
            SetColor(15, 12);
        else
            SetColor(15, 0);
        gotoxy(i, 6); printf(" ");
    }
    SetColor(15, 0);
    gotoxy(34, 6); printf("               ");
    gotoxy(34, 6); printf("\033[37m%d / %d\033[0m", poketmon0.INT[2], poketmon0.INT[1]);
    gotoxy(10, 4); printf("Lv.%d", poketmon0.Level);
    gotoxy(60, 5); printf("■ ■ ■ ■ ■ ■ ■ ■ ■ ■ ■ ■");
    gotoxy(60, 6); printf("■                     ■");
    gotoxy(60, 7); printf("■ ■ ■ ■ ■ ■ ■ ■ ■ ■ ■ ■");
    SetColor(0, 12);
    b = 0;
    for (int j = 62; j < 81; j++) {
        b += 1;
        if ((float)enemy.INT[2] > ((float)enemy.INT[1] / 20) * b)
            SetColor(15, 12);
        else
            SetColor(15, 0);
        gotoxy(j, 6); printf(" ");
    }
    SetColor(15, 0);
    gotoxy(84, 6); printf("               ");
    gotoxy(84, 6); printf("\033[37m%d / %d\033[0m", enemy.INT[2], enemy.INT[1]);
    gotoxy(60, 4); printf("Lv.%d", enemy.Level);
}

void Battle() {
    gotoxy(1, 32); printf("무슨 행동을 할까?");
    int POS = 0;
    while (1) {
        if (GetAsyncKeyState(0x41) & 0x8000)
            if (POS == 0) POS = 3;
            else POS -= 1;
        else if (GetAsyncKeyState(0x44) & 0x8000)
            if (POS == 3) POS = 0;
            else POS += 1;
        else if (GetAsyncKeyState('2') & 0x8000)
            poketmon0.INT[3] += 10;
        else if (GetAsyncKeyState('1') & 0x8000)
            ball.Logball += 10;
        else if (GetAsyncKeyState('3') & 0x8000)
            Map = 10;
        else if (GetAsyncKeyState('4') & 0x8000) {
            poketmon0.INT[2] = poketmon0.INT[1];
            BattleUI();
        }
        else if (GetAsyncKeyState('5') & 0x8000) {
            poketmon0.INT[2] = 1;
            BattleUI();
        }
        else if (GetAsyncKeyState(VK_RETURN) & 0x8000)
            break;
        switch (POS) {
        case 0:
            SetColor(11, 0);
            gotoxy(75, 35); printf("싸운다");
            SetColor(15, 0);
            gotoxy(85, 35); printf("볼");
            gotoxy(75, 38); printf("교체");
            gotoxy(85, 38); printf("정보");
            break;
        case 1:
            gotoxy(75, 35); printf("싸운다");
            SetColor(11, 0);
            gotoxy(85, 35); printf("볼");
            SetColor(15, 0);
            gotoxy(75, 38); printf("교체");
            gotoxy(85, 38); printf("정보");
            break;
        case 2:
            gotoxy(75, 35); printf("싸운다");
            gotoxy(85, 35); printf("볼");
            SetColor(11, 0);
            gotoxy(75, 38); printf("교체");
            SetColor(15, 0);
            gotoxy(85, 38); printf("정보");
            break;
        case 3:
            gotoxy(75, 35); printf("싸운다");
            gotoxy(85, 35); printf("볼");
            gotoxy(75, 38); printf("교체");
            SetColor(11, 0);
            gotoxy(85, 38); printf("정보");
            SetColor(15, 0);
            break;
        }
        Sleep(tick);
    }
    switch (POS)
    {
    case 0:
        Fight();
        break;
    case 1:
        Monsterball();
        break;
    case 2:
        PoketChange();
        break;
    case 3:
        Run();
        break;
    default:
        break;
    }
}

void enemyTurn() {
    int* ran = (int*)malloc(sizeof(int));
    if (ran == NULL) {
        printf("메모리 할당 실패\n");
        exit(1);
    }

    *ran = rand() % 2;

    switch (*ran) {
    case 0:
        Damage(enemy.sk1.SK_CHAR[0], enemy.sk1.SK_CHAR[1], enemy.sk1.SK_INT[0]);
        break;
    case 1:
        Damage(enemy.sk2.SK_CHAR[0], enemy.sk2.SK_CHAR[1], enemy.sk2.SK_INT[0]);
        break;
    }

    free(ran);

    Sleep(1000);
    LogReset();
    myTurn = 1;
}


void Run() {
    Sleep(tick);
    int POS = 0;
    waiting = 0;
    while (1) {
        if (GetAsyncKeyState(0x41))
            if (POS == 0) {
                POS = 2, waiting = 0;
            }
            else {
                POS -= 1, waiting = 0;
            }
        else if (GetAsyncKeyState(0x44))
            if (POS == 2) {
                POS = 0, waiting = 0;
            }
            else { POS += 1, waiting = 0; }
        else if (GetAsyncKeyState(VK_RETURN) & 0x8001)
            break;
        if (waiting == 0) {
            waiting = 1;
            SetValue();
            for (int i = 1; i < 30; i++) {
                gotoxy(50, i); printf("■");
            }
            gotoxy(3,42); printf("나가려면 Enter를 입력해주세요");
            switch (POS) {
            case 0:
                PoketMon(poketmon1.INT[0], 2, 7, 1);
                gotoxy(3, 31); printf("NO.%d %s [%s]",poketmon1.INT[0],poketmon1.CHAR[0],poketmon1.CHAR[1]);
                gotoxy(3, 32); printf("기술1: %s [%s] [위력:%d] [PP:%d]",poketmon1.sk1.SK_CHAR[0], poketmon1.sk1.SK_CHAR[1], poketmon1.sk1.SK_INT[0], poketmon1.sk1.SK_INT[1]);
                gotoxy(3, 33); printf("기술2: %s [%s] [위력:%d] [PP:%d]", poketmon1.sk2.SK_CHAR[0], poketmon1.sk2.SK_CHAR[1], poketmon1.sk2.SK_INT[0], poketmon1.sk2.SK_INT[1]);
                gotoxy(3, 34); printf("기술3: %s [%s] [위력:%d] [PP:%d]", poketmon1.sk3.SK_CHAR[0], poketmon1.sk3.SK_CHAR[1], poketmon1.sk3.SK_INT[0], poketmon1.sk3.SK_INT[1]);
                gotoxy(3, 35); printf("기술4: %s [%s] [위력:%d] [PP:%d]", poketmon1.sk4.SK_CHAR[0], poketmon1.sk4.SK_CHAR[1], poketmon1.sk4.SK_INT[0], poketmon1.sk4.SK_INT[1]);
                gotoxy(53, 2); printf("Hp: %d / %d    Level: %d", poketmon1.INT[2], poketmon1.INT[1],poketmon1.Level);
                gotoxy(53, 3); printf("Exp: %d / %d", poketmon1.LevelBar[0], poketmon1.LevelBar[1]);
                gotoxy(53, 4); printf("Attack / SAttack: %d / %d", poketmon1.INT[3], poketmon1.INT[4]);
                gotoxy(53, 5); printf("Defence / SDefence: %d / %d", poketmon1.INT[5], poketmon1.INT[6]);
                gotoxy(53, 6); printf("Speed: %d", poketmon1.INT[7]);
                gotoxy(53, 7); printf("Capture: %d", poketmon1.INT[8]);
                break;
            case 1:
                if (poketmon2.INT[0] != 0) {
                    PoketMon(poketmon2.INT[0], 2, 7, 1);
                    gotoxy(3, 31); printf("NO.%d %s [%s]", poketmon2.INT[0], poketmon1.CHAR[0], poketmon1.CHAR[1]);
                    gotoxy(3, 32); printf("기술1: %s [%s] [위력:%d] [PP:%d]", poketmon2.sk1.SK_CHAR[0], poketmon2.sk1.SK_CHAR[1], poketmon2.sk1.SK_INT[0], poketmon2.sk1.SK_INT[1]);
                    gotoxy(3, 33); printf("기술2: %s [%s] [위력:%d] [PP:%d]", poketmon2.sk2.SK_CHAR[0], poketmon2.sk2.SK_CHAR[1], poketmon2.sk2.SK_INT[0], poketmon2.sk2.SK_INT[1]);
                    gotoxy(3, 34); printf("기술3: %s [%s] [위력:%d] [PP:%d]", poketmon2.sk3.SK_CHAR[0], poketmon2.sk3.SK_CHAR[1], poketmon2.sk3.SK_INT[0], poketmon2.sk3.SK_INT[1]);
                    gotoxy(3, 35); printf("기술4: %s [%s] [위력:%d] [PP:%d]", poketmon2.sk4.SK_CHAR[0], poketmon2.sk4.SK_CHAR[1], poketmon2.sk4.SK_INT[0], poketmon2.sk4.SK_INT[1]);
                    gotoxy(53, 2); printf("Hp: %d / %d    Level: %d", poketmon2.INT[2], poketmon2.INT[1], poketmon2.Level);
                    gotoxy(53, 3); printf("Exp: %d / %d", poketmon2.LevelBar[0], poketmon2.LevelBar[1]);
                    gotoxy(53, 4); printf("Attack / SAttack: %d / %d", poketmon2.INT[3], poketmon2.INT[4]);
                    gotoxy(53, 5); printf("Defence / SDefence: %d / %d", poketmon2.INT[5], poketmon2.INT[6]);
                    gotoxy(53, 6); printf("Speed: %d", poketmon2.INT[7]);
                    gotoxy(53, 7); printf("Capture: %d", poketmon2.INT[8]);

                }
                break;
            case 2:
                if (poketmon3.INT[0] != 0) {
                    PoketMon(poketmon3.INT[0], 2, 7, 1);
                    gotoxy(3, 31); printf("NO.%d %s [%s]", poketmon3.INT[0], poketmon1.CHAR[0], poketmon1.CHAR[1]);
                    gotoxy(3, 32); printf("기술1: %s [%s] [위력:%d] [PP:%d]", poketmon3.sk1.SK_CHAR[0], poketmon3.sk1.SK_CHAR[1], poketmon3.sk1.SK_INT[0], poketmon3.sk1.SK_INT[1]);
                    gotoxy(3, 33); printf("기술2: %s [%s] [위력:%d] [PP:%d]", poketmon3.sk2.SK_CHAR[0], poketmon3.sk2.SK_CHAR[1], poketmon3.sk2.SK_INT[0], poketmon3.sk2.SK_INT[1]);
                    gotoxy(3, 34); printf("기술3: %s [%s] [위력:%d] [PP:%d]", poketmon3.sk3.SK_CHAR[0], poketmon3.sk3.SK_CHAR[1], poketmon3.sk3.SK_INT[0], poketmon3.sk3.SK_INT[1]);
                    gotoxy(3, 35); printf("기술4: %s [%s] [위력:%d] [PP:%d]", poketmon3.sk4.SK_CHAR[0], poketmon3.sk4.SK_CHAR[1], poketmon3.sk4.SK_INT[0], poketmon3.sk4.SK_INT[1]);
                    gotoxy(53, 2); printf("Hp: %d / %d    Level: %d", poketmon3.INT[2], poketmon3.INT[1], poketmon3.Level);
                    gotoxy(53, 3); printf("Exp: %d / %d", poketmon3.LevelBar[0], poketmon3.LevelBar[1]);
                    gotoxy(53, 4); printf("Attack / SAttack: %d / %d", poketmon3.INT[3], poketmon3.INT[4]);
                    gotoxy(53, 5); printf("Defence / SDefence: %d / %d", poketmon3.INT[5], poketmon3.INT[6]);
                    gotoxy(53, 6); printf("Speed: %d", poketmon3.INT[7]);
                    gotoxy(53, 7); printf("Capture: %d", poketmon3.INT[8]);

                }
                break;
            default: break;
            }
        }
        gotoxy(1, 30); printf(" ■ ■ ■ ■ ■ ■ ■ ■ ■ ■ ■ ■ ■ ■ ■ ■ ■ ■ ■ ■ ■ ■ ■ ■ ■ ■ ■ ■ ■ ■ ■ ■ ■ ■ ■ ■ ■ ■ ■ ■ ■ ■ ■ ■ ■ ■ ■ ■ ■");
        Sleep(tick);
    }
    SetValue();
    Animation(0);
    PoketMon(enemy.INT[0], 58, 11, 0);
}

void Fight() {
    LogReset();
    Sleep(tick);
    int POS = 0;
    while (1) {
        if (GetAsyncKeyState(0x41) & 0x8000)
            if (POS == 0) POS = 3;
            else POS -= 1;
        else if (GetAsyncKeyState(0x44) & 0x8000)
            if (POS == 3) POS = 0;
            else POS += 1;
        else if (GetAsyncKeyState(VK_RETURN) & 0x8000)
            break;
        switch (POS) {
        case 0:
            SetColor(11, 0);
            gotoxy(1, 31); printf("기술1.%s [%s] [위력:%d] [PP:%d]", poketmon0.sk1.SK_CHAR[0], poketmon0.sk1.SK_CHAR[1], poketmon0.sk1.SK_INT[0], poketmon0.sk1.SK_INT[1]);
            SetColor(15, 0);
            gotoxy(1, 32); printf("기술2.%s [%s] [위력:%d] [PP:%d]", poketmon0.sk2.SK_CHAR[0], poketmon0.sk2.SK_CHAR[1], poketmon0.sk2.SK_INT[0], poketmon0.sk2.SK_INT[1]);
            gotoxy(1, 33); printf("기술2.%s [%s] [위력:%d] [PP:%d]", poketmon0.sk3.SK_CHAR[0], poketmon0.sk3.SK_CHAR[1], poketmon0.sk3.SK_INT[0], poketmon0.sk3.SK_INT[1]);
            gotoxy(1, 34); printf("기술2.%s [%s] [위력:%d] [PP:%d]", poketmon0.sk4.SK_CHAR[0], poketmon0.sk4.SK_CHAR[1], poketmon0.sk4.SK_INT[0], poketmon0.sk4.SK_INT[1]);
            break;
        case 1:
            gotoxy(1, 31); printf("기술1.%s [%s] [위력:%d] [PP:%d]", poketmon0.sk1.SK_CHAR[0], poketmon0.sk1.SK_CHAR[1], poketmon0.sk1.SK_INT[0], poketmon0.sk1.SK_INT[1]);
            SetColor(11, 0);
            gotoxy(1, 32); printf("기술2.%s [%s] [위력:%d] [PP:%d]", poketmon0.sk2.SK_CHAR[0], poketmon0.sk2.SK_CHAR[1], poketmon0.sk2.SK_INT[0], poketmon0.sk2.SK_INT[1]);
            SetColor(15, 0);
            gotoxy(1, 33); printf("기술2.%s [%s] [위력:%d] [PP:%d]", poketmon0.sk3.SK_CHAR[0], poketmon0.sk3.SK_CHAR[1], poketmon0.sk3.SK_INT[0], poketmon0.sk3.SK_INT[1]);
            gotoxy(1, 34); printf("기술2.%s [%s] [위력:%d] [PP:%d]", poketmon0.sk4.SK_CHAR[0], poketmon0.sk4.SK_CHAR[1], poketmon0.sk4.SK_INT[0], poketmon0.sk4.SK_INT[1]);
            break;
        case 2:
            gotoxy(1, 31); printf("기술1.%s [%s] [위력:%d] [PP:%d]", poketmon0.sk1.SK_CHAR[0], poketmon0.sk1.SK_CHAR[1], poketmon0.sk1.SK_INT[0], poketmon0.sk1.SK_INT[1]);
            gotoxy(1, 32); printf("기술2.%s [%s] [위력:%d] [PP:%d]", poketmon0.sk2.SK_CHAR[0], poketmon0.sk2.SK_CHAR[1], poketmon0.sk2.SK_INT[0], poketmon0.sk2.SK_INT[1]);
            SetColor(11, 0);
            gotoxy(1, 33); printf("기술2.%s [%s] [위력:%d] [PP:%d]", poketmon0.sk3.SK_CHAR[0], poketmon0.sk3.SK_CHAR[1], poketmon0.sk3.SK_INT[0], poketmon0.sk3.SK_INT[1]);
            SetColor(15, 0);
            gotoxy(1, 34); printf("기술2.%s [%s] [위력:%d] [PP:%d]", poketmon0.sk4.SK_CHAR[0], poketmon0.sk4.SK_CHAR[1], poketmon0.sk4.SK_INT[0], poketmon0.sk4.SK_INT[1]);
            break;
        case 3:
            gotoxy(1, 31); printf("기술1.%s [%s] [위력:%d] [PP:%d]", poketmon0.sk1.SK_CHAR[0], poketmon0.sk1.SK_CHAR[1], poketmon0.sk1.SK_INT[0], poketmon0.sk1.SK_INT[1]);
            gotoxy(1, 32); printf("기술2.%s [%s] [위력:%d] [PP:%d]", poketmon0.sk2.SK_CHAR[0], poketmon0.sk2.SK_CHAR[1], poketmon0.sk2.SK_INT[0], poketmon0.sk2.SK_INT[1]);
            gotoxy(1, 33); printf("기술2.%s [%s] [위력:%d] [PP:%d]", poketmon0.sk3.SK_CHAR[0], poketmon0.sk3.SK_CHAR[1], poketmon0.sk3.SK_INT[0], poketmon0.sk3.SK_INT[1]);
            SetColor(11, 0);
            gotoxy(1, 34); printf("기술2.%s [%s] [위력:%d] [PP:%d]", poketmon0.sk4.SK_CHAR[0], poketmon0.sk4.SK_CHAR[1], poketmon0.sk4.SK_INT[0], poketmon0.sk4.SK_INT[1]);
            SetColor(15, 0);
            break;
        }
        Sleep(tick);
    }
    switch (POS)
    {
    case 0:
        if (poketmon0.sk1.SK_INT[1] == 0) {
            LogReset();
            gotoxy(1, 31); printf("이 기술은 더 이상 사용할 수 없습니다!");
            Sleep(1000);
            break;
        }
        poketmon0.sk1.SK_INT[1] -= 1;
        Damage(poketmon0.sk1.SK_CHAR[0],poketmon0.sk1.SK_CHAR[1],poketmon0.sk1.SK_INT[0]);
        myTurn = 0;
        break;
    case 1:
        if (poketmon0.sk2.SK_INT[1] == 0) {
            LogReset();
            gotoxy(1, 31); printf("이 기술은 더 이상 사용할 수 없습니다!");
            Sleep(1000);
            break;
        }
        poketmon0.sk2.SK_INT[1] -= 1;
        Damage(poketmon0.sk2.SK_CHAR[0], poketmon0.sk2.SK_CHAR[1], poketmon0.sk2.SK_INT[0]);
        myTurn = 0;
        break;
    case 2:
        if (poketmon0.sk3.SK_INT[1] == 0) {
            LogReset();
            gotoxy(1, 31); printf("이 기술은 더 이상 사용할 수 없습니다!");
            Sleep(1000);
            break;
        }
        poketmon0.sk3.SK_INT[1] -= 1;
        Damage(poketmon0.sk3.SK_CHAR[0], poketmon0.sk3.SK_CHAR[1], poketmon0.sk3.SK_INT[0]);
        myTurn = 0;
        break;
    case 3:
        if (poketmon0.sk4.SK_INT[1] == 0) {
            LogReset();
            gotoxy(1, 31); printf("이 기술은 더 이상 사용할 수 없습니다!");
            Sleep(1000);
            break;
        }
        poketmon0.sk4.SK_INT[1] -= 1;
        Damage(poketmon0.sk4.SK_CHAR[0], poketmon0.sk4.SK_CHAR[1], poketmon0.sk4.SK_INT[0]);
        myTurn = 0;
        break;
    }
    LogReset();
}

void Damage(char name[10],char type[10], int atk) {
    LogReset();
    if (myTurn == 1) {
        float multiplier = typeChart[Typechange(type)][Typechange(enemy.CHAR[1])];
        float ran = rand() % 16 + 85;
        double damage = ((atk * (poketmon0.INT[3] / enemy.INT[5]) / 5) * (ran / 100.0)) * multiplier;
        enemy.INT[2] -= (int)damage;
        gotoxy(1, 32);
        if (fabs(multiplier - 0.5) < epsilon)
            printf("효과가 별로인것 같다....");
        else if (fabs(multiplier - 1.0) < epsilon)
            printf("효과는 그저 그랬다");
        else if (fabs(multiplier - 2.0) < epsilon)
            printf("효과가 굉장했다!");
        gotoxy(1, 33); printf("당신은 %s에게 %d만큼의 데미지를 입혔다!", enemy.CHAR[0], (int)damage);
        BattleUI();
        Sleep(1000);
    }
    else if (myTurn == 0) {
        float multiplier = typeChart[Typechange(type)][Typechange(poketmon0.CHAR[1])];
        float ran = rand() % 16 + 85;
        double damage = ((atk * (enemy.INT[3] / poketmon0.INT[5]) / 5) * (ran / 100.0)) * multiplier;
        if (damage == 0) {
            damage = rand() % Map + 4;
        }
        poketmon0.INT[2] -= (int)damage;
        gotoxy(1, 32);
        if (fabs(multiplier - 0.5) < epsilon)
            printf("효과가 별로인것 같다....");
        else if (fabs(multiplier - 1.0) < epsilon)
            printf("효과는 그저 그랬다");
        else if (fabs(multiplier - 2.0) < epsilon)
            printf("효과가 굉장했다!");
        gotoxy(1, 32); printf("당신은 %s에게 %d만큼의 데미지를 입었다!", enemy.CHAR[0], (int)damage);
        BattleUI();
        Sleep(1000);
    };
    switch (No)
    {
    case 0:
        for (int i = 0; i < 8; i++) {
            poketmon1.INT[i] = poketmon0.INT[i];
        }
        for (int i = 0; i < 2; i++) {
            strcpy(poketmon1.CHAR[i], poketmon0.CHAR[i]);
            poketmon1.INT[i] = poketmon0.INT[i];
            strcpy(poketmon1.sk1.SK_CHAR[i], poketmon0.sk1.SK_CHAR[i]);
            strcpy(poketmon1.sk2.SK_CHAR[i], poketmon0.sk2.SK_CHAR[i]);
            strcpy(poketmon1.sk3.SK_CHAR[i], poketmon0.sk3.SK_CHAR[i]);
            strcpy(poketmon1.sk4.SK_CHAR[i], poketmon0.sk4.SK_CHAR[i]);
            poketmon1.sk1.SK_INT[i] = poketmon0.sk1.SK_INT[i];
            poketmon1.sk2.SK_INT[i] = poketmon0.sk2.SK_INT[i];
            poketmon1.sk3.SK_INT[i] = poketmon0.sk3.SK_INT[i];
            poketmon1.sk4.SK_INT[i] = poketmon0.sk4.SK_INT[i];
        }
        poketmon1.IndividualValue = poketmon0.IndividualValue;
        poketmon1.Level = poketmon0.Level;
        poketmon1.LevelBar[0] = poketmon0.LevelBar[0];
        poketmon1.LevelBar[1] = poketmon0.LevelBar[1];
        break;
    case 1:
        for (int i = 0; i < 8; i++) {
            poketmon2.INT[i] = poketmon0.INT[i];
        }
        for (int i = 0; i < 2; i++) {
            strcpy(poketmon2.CHAR[i], poketmon0.CHAR[i]);
            poketmon2.INT[i] = poketmon0.INT[i];
            strcpy(poketmon2.sk1.SK_CHAR[i], poketmon0.sk1.SK_CHAR[i]);
            strcpy(poketmon2.sk2.SK_CHAR[i], poketmon0.sk2.SK_CHAR[i]);
            strcpy(poketmon2.sk3.SK_CHAR[i], poketmon0.sk3.SK_CHAR[i]);
            strcpy(poketmon2.sk4.SK_CHAR[i], poketmon0.sk4.SK_CHAR[i]);
            poketmon2.sk1.SK_INT[i] = poketmon0.sk1.SK_INT[i];
            poketmon2.sk2.SK_INT[i] = poketmon0.sk2.SK_INT[i];
            poketmon2.sk3.SK_INT[i] = poketmon0.sk3.SK_INT[i];
            poketmon2.sk4.SK_INT[i] = poketmon0.sk4.SK_INT[i];
        }
        poketmon2.IndividualValue = poketmon0.IndividualValue;
        poketmon3.Level = poketmon0.Level;
        poketmon3.LevelBar[0] = poketmon0.LevelBar[0];
        poketmon3.LevelBar[1] = poketmon0.LevelBar[1];
        break;
    case 2:
        for (int i = 0; i < 8; i++) {
            poketmon3.INT[i] = poketmon0.INT[i];
        }
        for (int i = 0; i < 2; i++) {
            strcpy(poketmon3.CHAR[i], poketmon0.CHAR[i]);
            poketmon3.INT[i] = poketmon0.INT[i];
            strcpy(poketmon3.sk1.SK_CHAR[i], poketmon0.sk1.SK_CHAR[i]);
            strcpy(poketmon3.sk2.SK_CHAR[i], poketmon0.sk2.SK_CHAR[i]);
            strcpy(poketmon3.sk3.SK_CHAR[i], poketmon0.sk3.SK_CHAR[i]);
            strcpy(poketmon3.sk4.SK_CHAR[i], poketmon0.sk4.SK_CHAR[i]);
            poketmon3.sk1.SK_INT[i] = poketmon0.sk1.SK_INT[i];
            poketmon3.sk2.SK_INT[i] = poketmon0.sk2.SK_INT[i];
            poketmon3.sk3.SK_INT[i] = poketmon0.sk3.SK_INT[i];
            poketmon3.sk4.SK_INT[i] = poketmon0.sk4.SK_INT[i];
        }
        poketmon3.IndividualValue = poketmon0.IndividualValue;
        poketmon3.Level = poketmon0.Level;
        poketmon3.LevelBar[0] = poketmon0.LevelBar[0];
        poketmon3.LevelBar[1] = poketmon0.LevelBar[1];
        break;
    }
    if (enemy.INT[2] <= 0) {
        LogReset();
        gotoxy(1, 32); printf("당신은 %s을 쓰려트렸다!", enemy.CHAR[0]);
        Sleep(1000);
        Reward();
    }
    if (poketmon0.INT[2] <= 0 && (poketmon1.INT[2] > 0 || poketmon2.INT[2] > 0 || poketmon3.INT[2] > 0)) {
        LogReset();
        gotoxy(1, 32); printf("당신의 %s는 쓰러졌다!", poketmon0.CHAR[0]);
        Sleep(1000);
        PoketChange();
    }
    else if (poketmon0.INT[2] <= 0 && (poketmon1.INT[2] < 0 || poketmon2.INT[2] < 0 || poketmon3.INT[2] < 0)) {
        LogReset();
        gotoxy(1, 32); printf("당신의 %s는 쓰러졌다!", poketmon0.CHAR[0]);
        gotoxy(1, 33); printf("당신의 모든 포켓몬이 쓰러졌다!");
        gotoxy(1, 34); printf("당신의 여정은 여기까지다.");
        Sleep(1500);
        Quit();
    }
}

int Typechange(char type[10]) {
    if (strcmp(type, "Normal") == 0) {
        return 0;
    }
    else if (strcmp(type, "Fire") == 0) {
        return 1;
    }
    else if (strcmp(type, "Water") == 0) {
        return 2;
    }
    else if (strcmp(type, "Electric") == 0) {
        return 3;
    }
    else if (strcmp(type, "Grass") == 0) {
        return 4;
    }
    else if (strcmp(type, "Ice") == 0) {
        return 5;
    }
    else if (strcmp(type, "Fight") == 0) {
        return 6;
    }
    else if (strcmp(type, "Poison") == 0) {
        return 7;
    }
    else if (strcmp(type, "Ground") == 0) {
        return 8;
    }
    else if (strcmp(type, "Flying") == 0) {
        return 9;
    }
    else if (strcmp(type, "Psychic") == 0) {
        return 10;
    }
    else if (strcmp(type, "Bug") == 0) { 
        return 11;
    }
    else if (strcmp(type, "Rock") == 0) {
        return 12;
    }
    else if (strcmp(type, "Ghost") == 0) {
        return 13;
    }
    else if (strcmp(type, "Dragon") == 0) {
        return 14;
    }
    else if (strcmp(type, "Dark") == 0) {
        return 15;
    }
    else if (strcmp(type, "Steel") == 0) {
        return 16;
    }
    else if (strcmp(type, "Fairy") == 0) {
        return 17;
    }
}


void Monsterball() {
    LogReset();
    int POS = 0;
    float Grab = 0;
    long double percent;
    Sleep(tick);
    while (1) {
        if (GetAsyncKeyState(0x41) & 0x8000)
            if (POS == 0) POS = 4;
            else POS -= 1;
        else if (GetAsyncKeyState(0x44) & 0x8000)
            if (POS == 4) POS = 0;
            else POS += 1;
        else if (GetAsyncKeyState(VK_RETURN) & 0x8000)
            break;
        switch (POS) {
        case 0:
            SetColor(11, 0);
            gotoxy(1, 31); printf("몬스터볼:%d", ball.Poketball);
            SetColor(15, 0);
            gotoxy(1, 32); printf("슈퍼볼: % d", ball.Superball);
            gotoxy(1, 33); printf("하이퍼볼:%d", ball.Highperball);
            gotoxy(1, 34); printf("로그볼:%d", ball.Logball);
            gotoxy(1, 35); printf("마스터볼:%d", ball.Masterball);
            break;
        case 1:
            gotoxy(1, 31); printf("몬스터볼:%d", ball.Poketball);
            SetColor(11, 0);
            gotoxy(1, 32); printf("슈퍼볼: % d", ball.Superball);
            SetColor(15, 0);
            gotoxy(1, 33); printf("하이퍼볼:%d", ball.Highperball);
            gotoxy(1, 34); printf("로그볼:%d", ball.Logball);
            gotoxy(1, 35); printf("마스터볼:%d", ball.Masterball);
            break;
        case 2:
            gotoxy(1, 31); printf("몬스터볼:%d", ball.Poketball);
            gotoxy(1, 32); printf("슈퍼볼: % d", ball.Superball);
            SetColor(11, 0);
            gotoxy(1, 33); printf("하이퍼볼:%d", ball.Highperball);
            SetColor(15, 0);
            gotoxy(1, 34); printf("로그볼:%d", ball.Logball);
            gotoxy(1, 35); printf("마스터볼:%d", ball.Masterball);
            break;
        case 3:
            gotoxy(1, 31); printf("몬스터볼:%d", ball.Poketball);
            gotoxy(1, 32); printf("슈퍼볼: % d", ball.Superball);
            gotoxy(1, 33); printf("하이퍼볼:%d", ball.Highperball);
            SetColor(11, 0);
            gotoxy(1, 34); printf("로그볼:%d", ball.Logball);
            SetColor(15, 0);
            gotoxy(1, 35); printf("마스터볼:%d", ball.Masterball);
            break;
        case 4:
            gotoxy(1, 31); printf("몬스터볼:%d", ball.Poketball);
            gotoxy(1, 32); printf("슈퍼볼: % d", ball.Superball);
            gotoxy(1, 33); printf("하이퍼볼:%d", ball.Highperball);
            gotoxy(1, 34); printf("로그볼:%d", ball.Logball);
            SetColor(11, 0);
            gotoxy(1, 35); printf("마스터볼:%d", ball.Masterball);
            SetColor(15, 0);
            break;
        }
        Sleep(tick);
    }
    LogReset();
    switch (POS)
    {
    case 0:
        if (ball.Poketball == 0) {
            gotoxy(1, 31); printf("해당 몬스터볼의 개수가 부족합니다.");
            Sleep(1000);
            LogReset();
            break;
        }
        ball.Poketball -= 1;
        Grab = 1;
        break;
    case 1:
        if (ball.Highperball == 0) {
            gotoxy(1, 31); printf("해당 몬스터볼의 개수가 부족합니다.");
            Sleep(1000);
            LogReset();
            break;
        }
        ball.Highperball -= 1;
        Grab = 1.5;
        break;
    case 2:
        if (ball.Superball == 0) {
            gotoxy(1, 31); printf("해당 몬스터볼의 개수가 부족합니다.");
            Sleep(1000);
            LogReset();
            break;
        }
        ball.Superball -= 1;
        Grab = 2;
        break;
    case 3:
        if (ball.Logball == 0) {
            gotoxy(1, 31); printf("해당 몬스터볼의 개수가 부족합니다.");
            Sleep(1000);
            LogReset();
            break;
        }
        ball.Logball -= 1;
        Grab = 3;
        break;
    case 4:
        if (ball.Masterball == 0) {
            gotoxy(1, 31); printf("해당 몬스터볼의 개수가 부족합니다.");
            Sleep(1000);
            LogReset();
            break;
        }
        ball.Masterball -= 1;
        Grab = 1000;
        break;
    default:
        break;
    }
    if (Grab > 0) {
        int a = 0;
        percent = ((3 * enemy.INT[1] - 2 * enemy.INT[2]) * enemy.INT[8] * Grab) / (3 * enemy.INT[1]);
        if (percent >= 255) {
            gotoxy(1, 32); printf("%lf",percent);
            a = 4;
        }
        else if (percent < 255) {
            long double percent_b = 65535 * pow(sqrt(percent / 255), 4);
            long double percent_c;
            for (int i = 0; i < 4; i++) {
                percent_c = rand() % 65565;
                if (percent_c < percent_b) {
                    gotoxy(1 + i * 2, 31); printf("띵");
                    gotoxy(2 + i * 8, 32); printf("%.0lf", percent_b);
                    gotoxy(2 + i * 8, 33); printf("%.0lf", percent_c);
                    a += 1;
                    Sleep(1500);
                }
                else {
                    LogReset();
                    gotoxy(1, 32); printf("%s를 포획에 실패했습니다",enemy.CHAR[0]);
                    Sleep(1000);
                    LogReset();
                    myTurn = 0;
                    break;
                }
            }
        }
        if (a == 4) {
            int POS = 0;
            LogReset();
            gotoxy(1, 31); printf("%s를 포획했습니다.", enemy.CHAR[0]);
            Sleep(1000);
            LogReset();
            while (1) {
                if (GetAsyncKeyState('A') & 0x8000)
                    if (POS == 0) POS = 2;
                    else POS -= 1;
                else if (GetAsyncKeyState('D') & 0x8000)
                    if (POS == 2) POS = 0;
                    else POS += 1;
                else if (GetAsyncKeyState(VK_RETURN) & 0x8000)
                    break;
                switch (POS) {
                case 0:
                    SetColor(11, 0);
                    gotoxy(15, 35); printf("%s", poketmon1.CHAR[0]);
                    SetColor(15, 0);
                    gotoxy(35, 35); printf("%s", poketmon2.CHAR[0]);
                    gotoxy(55, 35); printf("%s", poketmon3.CHAR[0]);
                    break;
                case 1:
                    gotoxy(15, 35); printf("%s", poketmon1.CHAR[0]);
                    SetColor(11, 0);
                    gotoxy(35, 35); printf("%s", poketmon2.CHAR[0]);
                    SetColor(15, 0);
                    gotoxy(55, 35); printf("%s", poketmon3.CHAR[0]);
                    break;
                case 2:
                    SetColor(15, 0);
                    gotoxy(15, 35); printf("%s", poketmon1.CHAR[0]);
                    gotoxy(35, 35); printf("%s", poketmon2.CHAR[0]);
                    SetColor(11, 0);
                    gotoxy(55, 35); printf("%s", poketmon3.CHAR[0]);
                    break;
                }
                Sleep(tick);
            }
            switch (POS)
            {
            case 0:
                gotoxy(1, 31); printf("당신은 %s를 %s로 교체했다.", poketmon1.CHAR[0], enemy.CHAR[0]);
                for (int i = 0; i < 8; i++) {
                    poketmon1.INT[i] = enemy.INT[i];
                }
                for (int i = 0; i < 2; i++) {
                    strcpy(poketmon1.CHAR[i], enemy.CHAR[i]);
                    poketmon1.INT[i] = enemy.INT[i];
                    strcpy(poketmon1.sk1.SK_CHAR[i], enemy.sk1.SK_CHAR[i]);
                    strcpy(poketmon1.sk2.SK_CHAR[i], enemy.sk2.SK_CHAR[i]);
                    strcpy(poketmon1.sk3.SK_CHAR[i], enemy.sk3.SK_CHAR[i]);
                    strcpy(poketmon1.sk4.SK_CHAR[i], enemy.sk4.SK_CHAR[i]);
                    poketmon1.sk1.SK_INT[i] = enemy.sk1.SK_INT[i];
                    poketmon1.sk2.SK_INT[i] = enemy.sk2.SK_INT[i];
                    poketmon1.sk3.SK_INT[i] = enemy.sk3.SK_INT[i];
                    poketmon1.sk4.SK_INT[i] = enemy.sk4.SK_INT[i];
                }
                poketmon1.IndividualValue = enemy.IndividualValue;
                poketmon1.Level = enemy.Level;
                poketmon1.LevelBar[0] = enemy.LevelBar[0];
                poketmon1.LevelBar[1] = enemy.LevelBar[1];
                break;
            case 1:
                gotoxy(1, 31); printf("당신은 %s를 %s로 교체했다.", poketmon2.CHAR[0], enemy.CHAR[0]);
                for (int i = 0; i < 8; i++) {
                    poketmon2.INT[i] = enemy.INT[i];
                }
                for (int i = 0; i < 2; i++) {
                    strcpy(poketmon2.CHAR[i], enemy.CHAR[i]);
                    poketmon2.INT[i] = enemy.INT[i];
                    strcpy(poketmon2.sk1.SK_CHAR[i], enemy.sk1.SK_CHAR[i]);
                    strcpy(poketmon2.sk2.SK_CHAR[i], enemy.sk2.SK_CHAR[i]);
                    strcpy(poketmon2.sk3.SK_CHAR[i], enemy.sk3.SK_CHAR[i]);
                    strcpy(poketmon2.sk4.SK_CHAR[i], enemy.sk4.SK_CHAR[i]);
                    poketmon2.sk1.SK_INT[i] = enemy.sk1.SK_INT[i];
                    poketmon2.sk2.SK_INT[i] = enemy.sk2.SK_INT[i];
                    poketmon2.sk3.SK_INT[i] = enemy.sk3.SK_INT[i];
                    poketmon2.sk4.SK_INT[i] = enemy.sk4.SK_INT[i];
                }
                poketmon2.IndividualValue = enemy.IndividualValue;
                poketmon2.Level = enemy.Level;
                poketmon2.LevelBar[0] = enemy.LevelBar[0];
                poketmon2.LevelBar[1] = enemy.LevelBar[1];
                break;
            case 2:
                gotoxy(1, 31); printf("당신은 %s를 %s로 교체했다.", poketmon3.CHAR[0], enemy.CHAR[0]);
                for (int i = 0; i < 8; i++) {
                    poketmon3.INT[i] = enemy.INT[i];
                }
                for (int i = 0; i < 2; i++) {
                    strcpy(poketmon3.CHAR[i], enemy.CHAR[i]);
                    poketmon3.INT[i] = enemy.INT[i];
                    strcpy(poketmon3.sk1.SK_CHAR[i], enemy.sk1.SK_CHAR[i]);
                    strcpy(poketmon3.sk2.SK_CHAR[i], enemy.sk2.SK_CHAR[i]);
                    strcpy(poketmon3.sk3.SK_CHAR[i], enemy.sk3.SK_CHAR[i]);
                    strcpy(poketmon3.sk4.SK_CHAR[i], enemy.sk4.SK_CHAR[i]);
                    poketmon3.sk1.SK_INT[i] = enemy.sk1.SK_INT[i];
                    poketmon3.sk2.SK_INT[i] = enemy.sk2.SK_INT[i];
                    poketmon3.sk3.SK_INT[i] = enemy.sk3.SK_INT[i];
                    poketmon3.sk4.SK_INT[i] = enemy.sk4.SK_INT[i];
                }
                poketmon3.IndividualValue = enemy.IndividualValue;
                poketmon3.Level = enemy.Level;
                poketmon3.LevelBar[0] = enemy.LevelBar[0];
                poketmon3.LevelBar[1] = enemy.LevelBar[1];
                break;
            }
            Sleep(1000);
            SetValue();
            LogReset();
            run = 0;
            Reward();
        }
    }
}

void PoketChange() {
    LogReset();
    Sleep(tick);
    int POS = 0;
    while (1) {
        if (GetAsyncKeyState(0x41) & 0x8000)
            if (POS == 0) POS = 2;
            else POS -= 1;
        else if (GetAsyncKeyState(0x44) & 0x8000)
            if (POS == 2) POS = 0;
            else POS += 1;
        else if (GetAsyncKeyState(VK_RETURN) & 0x8000)
            break;
        switch (POS) {
        case 0:
            SetColor(11, 0);
            gotoxy(15, 35); printf("%s", poketmon1.CHAR[0]);
            SetColor(15, 0);
            gotoxy(35, 35); printf("%s", poketmon2.CHAR[0]);
            gotoxy(55, 35); printf("%s", poketmon3.CHAR[0]);
            break;
        case 1:
            gotoxy(15, 35); printf("%s", poketmon1.CHAR[0]);
            SetColor(11, 0);
            gotoxy(35, 35); printf("%s", poketmon2.CHAR[0]);
            SetColor(15, 0);
            gotoxy(55, 35); printf("%s", poketmon3.CHAR[0]);
            break;
        case 2:
            gotoxy(15, 35); printf("%s", poketmon1.CHAR[0]);
            gotoxy(35, 35); printf("%s", poketmon2.CHAR[0]);
            SetColor(11, 0);
            gotoxy(55, 35); printf("%s", poketmon3.CHAR[0]);
            SetColor(15, 0);
            break;
        }
        Sleep(tick);
    }
    LogReset();
    for (int i = 0; i < 8; i++) {
        poketmon4.INT[i] = poketmon0.INT[i];
    }
    for (int i = 0; i < 2; i++) {
        strcpy(poketmon4.CHAR[i], poketmon0.CHAR[i]);
        poketmon4.INT[i] = poketmon0.INT[i];
        strcpy(poketmon4.sk1.SK_CHAR[i], poketmon0.sk1.SK_CHAR[i]);
        strcpy(poketmon4.sk2.SK_CHAR[i], poketmon0.sk2.SK_CHAR[i]);
        strcpy(poketmon4.sk3.SK_CHAR[i], poketmon0.sk3.SK_CHAR[i]);
        strcpy(poketmon4.sk4.SK_CHAR[i], poketmon0.sk4.SK_CHAR[i]);
        poketmon4.sk1.SK_INT[i] = poketmon0.sk1.SK_INT[i];
        poketmon4.sk2.SK_INT[i] = poketmon0.sk2.SK_INT[i];
        poketmon4.sk3.SK_INT[i] = poketmon0.sk3.SK_INT[i];
        poketmon4.sk4.SK_INT[i] = poketmon0.sk4.SK_INT[i];
    }
    poketmon4.No2 = No;
    poketmon4.IndividualValue = poketmon0.IndividualValue;
    poketmon4.Level = poketmon0.Level;
    poketmon4.LevelBar[0] = poketmon0.LevelBar[0];
    poketmon4.LevelBar[1] = poketmon0.LevelBar[1];
    switch (POS)
    {
    case 0:
        if (strcmp(poketmon1.CHAR[0], "-") == 0 || poketmon1.INT[2] == 0 || No == 0) {
            gotoxy(1, 31); printf("해당 포켓몬으로는 변경이 불가능합니다.");
            Sleep(1000);
            LogReset();
            if (poketmon0.INT[2] <= 0) {
                PoketChange();
            }
            break;
        }
        gotoxy(1, 31); printf("당신은 %s로 교체했다.", poketmon1.CHAR[0]);
        EditMap(2, 11, 52, 29, ' ', 15, 0);
        PoketMon(poketmon1.INT[0], 2, 11, 1);
        myTurn = 0;
        poketmon0.IndividualValue = poketmon1.IndividualValue;
        poketmon0.Level = poketmon1.Level;
        poketmon0.LevelBar[0] = poketmon1.LevelBar[0];
        poketmon0.LevelBar[1] = poketmon1.LevelBar[1];
        No = 0;
        for (int i = 0; i < 8; i++) {
            poketmon0.INT[i] = poketmon1.INT[i];
        }
        for (int i = 0; i < 2; i++) {
            strcpy(poketmon0.CHAR[i], poketmon1.CHAR[i]);
            poketmon0.INT[i] = poketmon1.INT[i];
            strcpy(poketmon0.sk1.SK_CHAR[i], poketmon1.sk1.SK_CHAR[i]);
            strcpy(poketmon0.sk2.SK_CHAR[i], poketmon1.sk2.SK_CHAR[i]);
            strcpy(poketmon0.sk3.SK_CHAR[i], poketmon1.sk3.SK_CHAR[i]);
            strcpy(poketmon0.sk4.SK_CHAR[i], poketmon1.sk4.SK_CHAR[i]);
            poketmon0.sk1.SK_INT[i] = poketmon1.sk1.SK_INT[i];
            poketmon0.sk2.SK_INT[i] = poketmon1.sk2.SK_INT[i];
            poketmon0.sk3.SK_INT[i] = poketmon1.sk3.SK_INT[i];
            poketmon0.sk4.SK_INT[i] = poketmon1.sk4.SK_INT[i];
            change();
        }
        break;
    case 1:
        if (strcmp(poketmon2.CHAR[0], "-") == 0 || poketmon1.INT[2] == 0 || No == 1) {
            gotoxy(1, 31); printf("해당 포켓몬으로는 변경이 불가능합니다.");
            Sleep(1000); LogReset();
            if (poketmon0.INT[2] <= 0) {
                PoketChange();
            }
            break;
        }
        gotoxy(1, 31); printf("당신은 %s로 교체했다.", poketmon2.CHAR[0]);
        EditMap(2, 11, 52, 29, ' ', 15, 0);
        PoketMon(poketmon2.INT[0], 2, 11, 1);
        poketmon0.IndividualValue = poketmon2.IndividualValue;
        poketmon0.Level = poketmon2.Level;
        poketmon0.LevelBar[0] = poketmon2.LevelBar[0];
        poketmon0.LevelBar[1] = poketmon2.LevelBar[1];
        No = 1;
        myTurn = 0;
        for (int i = 0; i < 8; i++) {
            poketmon0.INT[i] = poketmon2.INT[i];
        }
        for (int i = 0; i < 2; i++) {
            strcpy(poketmon0.CHAR[i], poketmon2.CHAR[i]);
            poketmon0.INT[i] = poketmon2.INT[i];
            strcpy(poketmon0.sk1.SK_CHAR[i], poketmon2.sk1.SK_CHAR[i]);
            strcpy(poketmon0.sk2.SK_CHAR[i], poketmon2.sk2.SK_CHAR[i]);
            strcpy(poketmon0.sk3.SK_CHAR[i], poketmon2.sk3.SK_CHAR[i]);
            strcpy(poketmon0.sk4.SK_CHAR[i], poketmon2.sk4.SK_CHAR[i]);
            poketmon0.sk1.SK_INT[i] = poketmon2.sk1.SK_INT[i];
            poketmon0.sk2.SK_INT[i] = poketmon2.sk2.SK_INT[i];
            poketmon0.sk3.SK_INT[i] = poketmon2.sk3.SK_INT[i];
            poketmon0.sk4.SK_INT[i] = poketmon2.sk4.SK_INT[i];
            change();
        }
        break;
    case 2:
        if (strcmp(poketmon3.CHAR[0], "-") == 0 || poketmon1.INT[2] == 0 || No == 2) {
            gotoxy(1, 31); printf("해당 포켓몬으로는 변경이 불가능합니다.");
            Sleep(1000); LogReset();
            if (poketmon0.INT[2] <= 0) {
                PoketChange();
            }
            break;
        }
        gotoxy(1, 31); printf("당신은 %s로 교체했다.", poketmon3.CHAR[0]);
        EditMap(2, 11, 52, 29, ' ', 15, 0);
        PoketMon(poketmon3.INT[0], 2, 11, 1);
        poketmon0.IndividualValue = poketmon3.IndividualValue;
        poketmon0.Level = poketmon3.Level;
        poketmon0.LevelBar[0] = poketmon3.LevelBar[0];
        poketmon0.LevelBar[1] = poketmon3.LevelBar[1];
        No = 2;
        myTurn = 0;
        for (int i = 0; i < 8; i++) {
            poketmon0.INT[i] = poketmon3.INT[i];
        }
        for (int i = 0; i < 2; i++) {
            strcpy(poketmon0.CHAR[i], poketmon3.CHAR[i]);
            poketmon0.INT[i] = poketmon3.INT[i];
            strcpy(poketmon0.sk1.SK_CHAR[i], poketmon3.sk1.SK_CHAR[i]);
            strcpy(poketmon0.sk2.SK_CHAR[i], poketmon3.sk2.SK_CHAR[i]);
            strcpy(poketmon0.sk3.SK_CHAR[i], poketmon3.sk3.SK_CHAR[i]);
            strcpy(poketmon0.sk4.SK_CHAR[i], poketmon3.sk4.SK_CHAR[i]);
            poketmon0.sk1.SK_INT[i] = poketmon3.sk1.SK_INT[i];
            poketmon0.sk2.SK_INT[i] = poketmon3.sk2.SK_INT[i];
            poketmon0.sk3.SK_INT[i] = poketmon3.sk3.SK_INT[i];
            poketmon0.sk4.SK_INT[i] = poketmon3.sk4.SK_INT[i];
            change();
        }
        break;
    default:
        break;
    }
    BattleUI();
    Sleep(1000);
    LogReset();
}

void change() {
    switch (poketmon4.No2)
    {
    case 0:
        for (int i = 0; i < 8; i++) {
            poketmon1.INT[i] = poketmon4.INT[i];
        }
        for (int i = 0; i < 2; i++) {
            strcpy(poketmon1.CHAR[i], poketmon4.CHAR[i]);
            poketmon1.INT[i] = poketmon4.INT[i];
            strcpy(poketmon1.sk1.SK_CHAR[i], poketmon4.sk1.SK_CHAR[i]);
            strcpy(poketmon1.sk2.SK_CHAR[i], poketmon4.sk2.SK_CHAR[i]);
            strcpy(poketmon1.sk3.SK_CHAR[i], poketmon4.sk3.SK_CHAR[i]);
            strcpy(poketmon1.sk4.SK_CHAR[i], poketmon4.sk4.SK_CHAR[i]);
            poketmon1.sk1.SK_INT[i] = poketmon4.sk1.SK_INT[i];
            poketmon1.sk2.SK_INT[i] = poketmon4.sk2.SK_INT[i];
            poketmon1.sk3.SK_INT[i] = poketmon4.sk3.SK_INT[i];
            poketmon1.sk4.SK_INT[i] = poketmon4.sk4.SK_INT[i];
        }
        poketmon1.IndividualValue = poketmon4.IndividualValue;
        poketmon1.Level = poketmon4.Level;
        poketmon1.LevelBar[0] = poketmon4.LevelBar[0];
        poketmon1.LevelBar[1] = poketmon4.LevelBar[1];
        break;
    case 1:
        for (int i = 0; i < 8; i++) {
            poketmon2.INT[i] = poketmon4.INT[i];
        }
        for (int i = 0; i < 2; i++) {
            strcpy(poketmon2.CHAR[i], poketmon4.CHAR[i]);
            poketmon2.INT[i] = poketmon4.INT[i];
            strcpy(poketmon2.sk1.SK_CHAR[i], poketmon4.sk1.SK_CHAR[i]);
            strcpy(poketmon2.sk2.SK_CHAR[i], poketmon4.sk2.SK_CHAR[i]);
            strcpy(poketmon2.sk3.SK_CHAR[i], poketmon4.sk3.SK_CHAR[i]);
            strcpy(poketmon2.sk4.SK_CHAR[i], poketmon4.sk4.SK_CHAR[i]);
            poketmon2.sk1.SK_INT[i] = poketmon4.sk1.SK_INT[i];
            poketmon2.sk2.SK_INT[i] = poketmon4.sk2.SK_INT[i];
            poketmon2.sk3.SK_INT[i] = poketmon4.sk3.SK_INT[i];
            poketmon2.sk4.SK_INT[i] = poketmon4.sk4.SK_INT[i];
        }
        poketmon2.IndividualValue = poketmon4.IndividualValue;
        poketmon2.Level = poketmon4.Level;
        poketmon2.LevelBar[0] = poketmon4.LevelBar[0];
        poketmon2.LevelBar[1] = poketmon4.LevelBar[1];
        break;
    case 2:
        for (int i = 0; i < 8; i++) {
            poketmon3.INT[i] = poketmon4.INT[i];
        }
        for (int i = 0; i < 2; i++) {
            strcpy(poketmon3.CHAR[i], poketmon4.CHAR[i]);
            poketmon3.INT[i] = poketmon4.INT[i];
            strcpy(poketmon3.sk1.SK_CHAR[i], poketmon4.sk1.SK_CHAR[i]);
            strcpy(poketmon3.sk2.SK_CHAR[i], poketmon4.sk2.SK_CHAR[i]);
            strcpy(poketmon3.sk3.SK_CHAR[i], poketmon4.sk3.SK_CHAR[i]);
            strcpy(poketmon3.sk4.SK_CHAR[i], poketmon4.sk4.SK_CHAR[i]);
            poketmon3.sk1.SK_INT[i] = poketmon4.sk1.SK_INT[i];
            poketmon3.sk2.SK_INT[i] = poketmon4.sk2.SK_INT[i];
            poketmon3.sk3.SK_INT[i] = poketmon4.sk3.SK_INT[i];
            poketmon3.sk4.SK_INT[i] = poketmon4.sk4.SK_INT[i];
        }
        poketmon3.IndividualValue = poketmon4.IndividualValue;
        poketmon3.Level = poketmon4.Level;
        poketmon3.LevelBar[0] = poketmon4.LevelBar[0];
        poketmon3.LevelBar[1] = poketmon4.LevelBar[1];
        break;
    default:
        break;
    }
}

void LogReset() {
    for (int i = 31; i < Map_Y_Max - 1; i++)
    {
        for (int j = 1; j < 69; j++) {
            mapData[j][i] = ' '; // 공백값 입력
            mapTxtData[j][i] = 15; // 좌표에 글자 색 삽입
            mapBgData[j][i] = 0; // 좌표에 배경 색 삽입
            SetColor(mapTxtData[j][i], mapBgData[j][i]); //맵 데이터 색 설정
            gotoxy(j, i); // 좌표 가기
            printf("%c", mapData[j][i]);
        }
    }
}

void PoketMon(int Name, int startX, int startY, int flip) {
    FILE* file;
    char line[1024];
    char filepath[256];
    int Data[Map_Y_Max][Map_X_Max];
    int rows = 0, cols = 0;
    int endX, endY;
    endX = 40, endY = 25;
    // 포켓몬 데이터 파일 설정
    switch (Name) {
    case 0: // 몬스터볼
        strcpy(filepath, "poketballData.txt");
        break;
    case 4:
        if (flip == 1) {
            startX + 2;
        }
        strcpy(filepath, "파이리Data.txt");
        break;
    case 7: 
        strcpy(filepath, "꼬북이Data.txt");
        break;
    case 1: 
        strcpy(filepath, "이상해씨Data.txt");
        break;
    case 10: 
        strcpy(filepath, "캐터피Data.txt");
        break;
    case 11: 
        endX = 42;
        strcpy(filepath, "단데기Data.txt");
        break;
    case 19:
        startY -= 3;
        if (flip == 0) {
             startX -= 4;
        }
        strcpy(filepath, "꼬렛Data.txt");
        break;
    case 43:
        strcpy(filepath, "뚜벅초Data.txt");
        break;
    case 265:
        endX = 42;
        strcpy(filepath, "개무소Data.txt");
        break;
    case 509:
        startY -= 3;
        if (flip == 0) {
            startX -= 4;
        }
        strcpy(filepath, "쌔비냥Data.txt");
        break;
    default:
        printf("잘못된 Name 값입니다: %d\n", Name);
        return;
    }

    // 파일 읽기
    file = fopen(filepath, "r");
    if (file == NULL) {
        printf("파일을 열 수 없습니다: %s\n", filepath);
        return;
    }

    while (fgets(line, sizeof(line), file)) {
        int col_index = 0;
        char* token = strtok(line, "{, }");
        while (token != NULL) {
            Data[rows][col_index++] = atoi(token);
            token = strtok(NULL, "{, }");
        }
        if (cols == 0) {
            cols = col_index;
        }
        rows++;
    }
    fclose(file);

    // 맵에 데이터 적용
    for (int y = 0; y < endY; y++) {
        for (int x = 0; x < endX; x++) {
            int actualX = flip ? (endX - 1 - x) : x; // flip이 1이면 좌우 반전
            int bgColor = Data[y][actualX];
            if (bgColor != 0) { // 0이 아닌 경우만 배경색 설정
                EditMap(startX + x, startY + y, startX + x, startY + y, ' ', 0, bgColor);
            }
        }
    }
}

void StartSetting() {
    int POS = 0;
    while (1) {
        if (GetAsyncKeyState(0x41))
            if (POS == 0) {
                POS = 2, waiting = 0;
            }
            else {
                POS -= 1, waiting = 0;
            }
        else if (GetAsyncKeyState(0x44))
            if (POS == 2) {
                POS = 0, waiting = 0;
            }
            else { POS += 1, waiting = 0; }
        else if (GetAsyncKeyState(VK_RETURN) & 0x8001)
            break;
        if (waiting == 0) {
            waiting = 1;
            SetValue();
            switch (POS) {
            case 0:
                PoketMon(4, 30, 8,0);
                gotoxy(3, 31); printf("N0004. 파이리 [불꽃]");
                gotoxy(3, 32); printf("기술1: 할퀴기 [노말] [위력:40] [PP:35]");
                gotoxy(3, 33); printf("단단하고 뾰족한 날카로운 손톱으로 상대를 할퀴어서 공격한다.");
                gotoxy(3, 34); printf("기술2: 불대문자 [불꽃] [위력:60] [PP:15]");
                gotoxy(3, 35); printf("강력한 불꽃을 회전시켜 상대에게 발사한다.");
                break;
            case 1:
                PoketMon(7, 30, 8,0);
                gotoxy(3, 31); printf("N0007. 꼬북이 [물]");
                gotoxy(3, 32); printf("기술1: 태클 [노말] [위력:40] [PP:35]");
                gotoxy(3, 33); printf("기본적인 몸통박치기 공격으로 상대에게 피해를 준다.");
                gotoxy(3, 34); printf("기술2: 물대포 [물] [위력:60] [PP:15]");
                gotoxy(3, 35); printf("강력한 수압의 물대포를 상대에게 발사한다.");
                break;
            case 2:
                PoketMon(1, 30, 8,0);
                gotoxy(3, 31); printf("N0001. 이상해씨 [풀]");
                gotoxy(3, 32); printf("기술1: Tackle [노말] [위력:40] [PP:35]");
                gotoxy(3, 33); printf("기본적인 몸통박치기 공격으로 상대에게 피해를 준다.");
                gotoxy(3, 34); printf("기술2: 덩쿨채찍 [풀] [위력:60] [PP:15]");
                gotoxy(3, 35); printf("날카로운 덩쿨을 채찍처럼 휘둘러 상대에게 피해를 준다.");
                break;
            default: break;
            }
        }
        gotoxy(1, 30); printf(" ■ ■ ■ ■ ■ ■ ■ ■ ■ ■ ■ ■ ■ ■ ■ ■ ■ ■ ■ ■ ■ ■ ■ ■ ■ ■ ■ ■ ■ ■ ■ ■ ■ ■ ■ ■ ■ ■ ■ ■ ■ ■ ■ ■ ■ ■ ■ ■ ■");
        Sleep(tick);
    }
    SetValue();
    FILE* file = fopen("poketmonData.txt", "r");
    char buffer[256];
    int currentLine = 0;
    while (fgets(buffer, sizeof(buffer), file)) {
        currentLine++;
        if (currentLine == POS + 1) {
            sscanf(buffer,
                "%s %s %s %s %s %s %s %s %s %s %d %d %d %d %d %d %d %d %d %d %d %d %d %d %d %d %d",
                poketmon1.CHAR[0], poketmon1.CHAR[1],
                poketmon1.sk1.SK_CHAR[0], poketmon1.sk1.SK_CHAR[1],
                poketmon1.sk2.SK_CHAR[0], poketmon1.sk2.SK_CHAR[1],
                poketmon1.sk3.SK_CHAR[0], poketmon1.sk3.SK_CHAR[1],
                poketmon1.sk4.SK_CHAR[0], poketmon1.sk4.SK_CHAR[1],
                &poketmon1.INT[0], &poketmon1.INT[1], &poketmon1.INT[2], &poketmon1.INT[3],
                &poketmon1.INT[4], &poketmon1.INT[5], &poketmon1.INT[6], &poketmon1.INT[7], &poketmon1.INT[8],
                &poketmon1.sk1.SK_INT[0], &poketmon1.sk1.SK_INT[1],
                &poketmon1.sk2.SK_INT[0], &poketmon1.sk2.SK_INT[1],
                &poketmon1.sk3.SK_INT[0], &poketmon1.sk3.SK_INT[1],
                &poketmon1.sk4.SK_INT[0], &poketmon1.sk4.SK_INT[1]);
            break;
        }
    }
    fclose(file);
    poketmon1.IndividualValue = rand() % 31;
    poketmon1.Level = 5;
    poketmon1.LevelBar[0] = 0;
    poketmon1.LevelBar[1] = (int)(((6 / 5) * poketmon1.Level * poketmon1.Level * poketmon1.Level) - (15 * poketmon1.Level * poketmon1.Level) + (100 * poketmon1.Level) - 140);
    poketmon1.INT[2] = (int)(((2 * poketmon1.INT[2] + poketmon1.IndividualValue + 31.5 + 100) * (poketmon1.Level / 100.0)) + 10);
    poketmon1.INT[1] = poketmon1.INT[2];
    for (int i = 3; i < 8; i++) {
        poketmon1.INT[i] = (int)((2 * poketmon1.INT[i] + poketmon1.IndividualValue + 31.5) * (poketmon1.Level / 100.0) + 5);
    }
    strcpy(poketmon2.CHAR[0], "-");
    strcpy(poketmon3.CHAR[0], "-");
}

void StartGame() {
    PLAYER player;
    CursorView(0);
    int POS = 0;
    system("title C'KetMon");
    printf("*Warning*\n");
    printf("Using fullscreen\n");
    printf("Do not use korean name\n");
    printf("Enter your trainer's name:");
    scanf("%s", &player.name);
    system("mode con: cols=150 lines=44");
    SetValue();
    Screen();
    PoketMon(0, 40, 5,0);
    gotoxy(18, 35); printf("시작하기");
    gotoxy(78, 35); printf("게임종료");
    while (1) {
        if (GetAsyncKeyState(0x41))
            if (POS == 0) POS = 1;
            else POS -= 1;
        else if (GetAsyncKeyState(0x44))
            if (POS == 1) POS = 0;
            else POS += 1;
        else if (GetAsyncKeyState(VK_RETURN) & 0x8000)
            break;
        switch (POS) {
        case 0:
            SetColor(11, 0);
            gotoxy(18, 35); printf("시작하기");
            SetColor(15, 0);
            gotoxy(78, 35); printf("게임종료");
            break;
        case 1:
            SetColor(15, 0);
            gotoxy(18, 35); printf("시작하기");
            SetColor(11, 0);
            gotoxy(78, 35); printf("게임종료");
            SetColor(15, 0);
            break;
        default: break;
        }
        Sleep(tick);
    }
    SetValue();
    if (POS == 0) {
        StartSetting();
    }
    else if (POS == 1) {
        cls;
        Quit();
    }
    return 0;
}

void Screen() {
    gotoxy(0, 0); printf("■ ■ ■ ■ ■ ■ ■ ■ ■ ■ ■ ■ ■ ■ ■ ■ ■ ■ ■ ■ ■ ■ ■ ■ ■ ■ ■ ■ ■ ■ ■ ■ ■ ■ ■ ■ ■ ■ ■ ■ ■ ■ ■ ■ ■ ■ ■ ■ ■ ■ ■");
    for (int i = 1; i < 43; i++) {
        gotoxy(0, i);
        printf("■                                                                                                   ■");
    }
    gotoxy(0, 43); printf("■ ■ ■ ■ ■ ■ ■ ■ ■ ■ ■ ■ ■ ■ ■ ■ ■ ■ ■ ■ ■ ■ ■ ■ ■ ■ ■ ■ ■ ■ ■ ■ ■ ■ ■ ■ ■ ■ ■ ■ ■ ■ ■ ■ ■ ■ ■ ■ ■ ■ ■");
}

void SetValue() {
    for (int i = 1; i < Map_Y_Max - 1; i++)
    {
        for (int j = 1; j < Map_X_Max - 2; j++) {
            mapData[j][i] = ' '; // 공백값 입력
            mapTxtData[j][i] = 15; // 좌표에 글자 색 삽입
            mapBgData[j][i] = 0; // 좌표에 배경 색 삽입
        }
    }
    SetColor(15, 0);
    DrawMap();
}

void EditMap(int x1, int y1, int x2, int y2, char value, int txt, int bg) {
    for (int x = x1; x <= x2; x++) {
        for (int y = y1; y <= y2; y++) {
            mapData[x][y] = value; // 좌표에 값 삽입
            mapTxtData[x][y] = txt; // 좌표에 글자 색 삽입
            mapBgData[x][y] = bg; // 좌표에 배경 색 삽입
            SetColor(mapTxtData[x][y], mapBgData[x][y]); //맵 데이터 색 설정
            gotoxy(x, y); // 좌표 가기
            printf("%c", mapData[x][y]);
        }
    }
    SetColor(15, 0);
}

void DrawMap() {
    for (int i = 1; i < Map_Y_Max - 1; i++) {
        for (int j = 1; j < Map_X_Max - 2; j++) {
            SetColor(mapTxtData[j][i], mapBgData[j][i]); //맵 데이터 색 설정
            gotoxy(j, i); // 좌표 가기
            printf("%c", mapData[j][i]); // 맵 데이터 값 출력
        }
    }
    SetColor(15, 0);
}

void Quit() {
    exit(0);
}

void gotoxy(int x, int y) {
    COORD pos = { x,y };
    SetConsoleCursorPosition(GetStdHandle(STD_OUTPUT_HANDLE), pos);
}

void SetColor(int txt, int bg) {
    SetConsoleTextAttribute(GetStdHandle(STD_OUTPUT_HANDLE), txt + bg * 16);
}

void CursorView(char show)
{
    HANDLE hConsole;
    CONSOLE_CURSOR_INFO ConsoleCursor;

    hConsole = GetStdHandle(STD_OUTPUT_HANDLE);

    ConsoleCursor.bVisible = show;
    ConsoleCursor.dwSize = 1;

    SetConsoleCursorInfo(hConsole, &ConsoleCursor);
}
