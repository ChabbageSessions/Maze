#include <DxLib.h>
#include <vector>
#include <cstdlib>
#include <ctime>
#include <queue>

using namespace std;

const int WHITE = GetColor(255, 255, 255);
const int BLACK = GetColor(0, 0, 0);
const int RED = GetColor(255, 0, 0);
const int GREEN = GetColor(0, 255, 0);
const int BLUE = GetColor(0, 0, 255);
const int CYAN = GetColor(101, 187, 233);
const int YELLOW = GetColor(255, 255, 0);

const int ROWS = 25;
const int COLS = 25;

// マスの種類
const int M_ROAD = 0;
const int M_WALL = 1;
const int M_PILLAR = 2;
const int M_START = 3;
const int M_GOAL = 4;
const int M_PATH = 5;
const int M_VISITED = 6; // 探索済み
const int M_FRONTIER = 7; // キューに入った（探索候補）

int dr[4] = { 1, -1, 0, 0 };
int dc[4] = { 0, 0, 1, -1 };

std::vector<std::vector<int>> maze(ROWS, std::vector<int>(COLS, M_ROAD));

// 関数宣言
void createMaze();
void setWall(int r, int c, bool flg);
void showMaze();
bool bfs(int sr, int sc, int gr, int gc);
bool dfs(int r, int c, int gr, int gc, vector<vector<bool>>& visited);

int WINAPI WinMain(HINSTANCE, HINSTANCE, LPSTR, int)
{
	SetGraphMode(800, 600, 32);
	ChangeWindowMode(true);
	if (DxLib_Init() == -1)
	{
		return -1;
	}

	SetDrawScreen(DX_SCREEN_BACK);
	srand((unsigned)time(NULL));

	createMaze();

	while (ProcessMessage() == 0)
	{
		ClearDrawScreen();
		DrawBox(0, 0, 800, 600, WHITE, TRUE);
		showMaze();
		ScreenFlip();
	}

	DxLib_End();
	return 0;
}

void createMaze()
{
	// 1.外壁を作る
	for (int r = 0; r < ROWS; r++)
	{
		for (int c = 0; c < COLS; c++)
		{
			maze[r][c] = (r == 0 || c == 0 || r == ROWS - 1 || c == COLS - 1) ? M_WALL : M_ROAD;
		}
	}

	// 2.柱を配置
	for (int r = 0; r < ROWS; r++)
	{
		for (int c = 0; c < COLS; c++)
		{
			if (maze[r][c] == M_WALL)
			{
				continue;
			}
			maze[r][c] = (r % 2 == 0 && c % 2 == 0) ? M_PILLAR : M_ROAD;
		}
	}

	// 3.柱から壁を伸ばす
	for (int r = 2; r < ROWS; r++)
	{
		for (int c = 2; c < COLS; c++)
		{
			if (maze[r][c] == M_PILLAR)
			{
				if (r == 2)
				{
					setWall(r, c, true);	// 1段目の柱は上下左右
				}
				else
				{
					setWall(r, c, false);	// 2段目以降は下左右
				}
			}
		}
	}

	// スタートとゴールを設定
	int sr = 1, sc = 1;
	int gr = ROWS - 2, gc = COLS - 2;

	maze[sr][sc] = M_START;
	maze[gr][gc] = M_GOAL;

	// bfs探索
	bfs(sr, sc, gr, gc);

	// dfs探索(深さ優先探索)
	//vector<vector<bool>> visited(ROWS, vector<bool>(COLS, false));
	//dfs(sr, sc, gr, gc, visited);
}

// 壁を設定する関数
void setWall(int r, int c, bool flg)
{
	// 上下左右の候補
	int max = (flg) ? 4 : 3;
	int rdm = rand() % max;
	if (rdm == 0)
	{
		maze[r][c - 1] = M_WALL;	// 左
	}
	if (rdm == 1)
	{
		maze[r][c + 1] = M_WALL;	// 右
	}
	if (rdm == 2)
	{
		maze[r + 1][c] = M_WALL;	// 下
	}

	if (rdm == 3 && flg)
	{
		maze[r - 1][c] = M_WALL;	// 上
	}
}

// 迷路描画
void showMaze()
{
	int size = (int)((600 * 0.8) / ROWS);	// セルサイズ
	int oX = 400 - COLS * size / 2;	// 中央寄せ
	int oY = 300 - ROWS * size / 2;

	for (int r = 0; r < ROWS; r++)
	{
		for (int c = 0; c < COLS; c++)
		{
			if (maze[r][c] == M_ROAD) continue;
			int color = (maze[r][c] == M_WALL) ? BLACK : BLACK;
			int x = oX + c * size;
			int y = oY + r * size;
			DrawBox(x, y, x + size, y + size, color, TRUE);

			if (maze[r][c] == M_START)
			{
				DrawBox(x, y, x + size, y + size, GREEN, TRUE);
			}
			else if (maze[r][c] == M_GOAL)
			{
				DrawBox(x, y, x + size, y + size, YELLOW, TRUE);
			}
			else if (maze[r][c] == M_PATH)
			{
				DrawBox(x, y, x + size, y + size, BLUE, TRUE);
			}
			else if (maze[r][c] == M_VISITED)
			{
				DrawBox(x, y, x + size, y + size, CYAN, TRUE);
			}
			else if (maze[r][c] == M_FRONTIER)
			{
				DrawBox(x, y, x + size, y + size, GetColor(180, 255, 180), TRUE); // 薄緑
			}
		}
	}
}

// BFS探索
bool bfs(int sr, int sc, int gr, int gc) {
	queue<pair<int, int>> q;
	vector<vector<pair<int, int>>> prev(ROWS, vector<pair<int, int>>(COLS, make_pair(-1, -1)));
	q.push(make_pair(sr, sc));
	prev[sr][sc] = make_pair(sr, sc);
	while (!q.empty()) {
		pair<int, int> cur = q.front(); q.pop();
		int r = cur.first;
		int c = cur.second; // 探索済みとして色変更

		if (maze[r][c] != M_START && maze[r][c] != M_GOAL)
			maze[r][c] = M_VISITED; // 画面更新（アニメーション）
		ClearDrawScreen();
		DrawBox(0, 0, 800, 600, WHITE, TRUE);
		showMaze();
		ScreenFlip();
		WaitTimer(20);

		if (r == gr && c == gc)
		{
			// 経路復元
			while (!(r == sr && c == sc))
			{
				if (maze[r][c] != M_START && maze[r][c] != M_GOAL)
					maze[r][c] = M_PATH;

				pair<int, int> p = prev[r][c];
				r = p.first;
				c = p.second; // 経路復元のアニメーション
				ClearDrawScreen();
				DrawBox(0, 0, 800, 600, WHITE, TRUE);
				showMaze();
				ScreenFlip();
				WaitTimer(30);
			}
			return true;
		}

		for (int i = 0; i < 4; i++)
		{
			int nr = r + dr[i];
			int nc = c + dc[i];
			if (maze[nr][nc] == M_WALL || maze[nr][nc] == M_PILLAR) continue;
			if (prev[nr][nc].first != -1) continue;
			prev[nr][nc] = make_pair(r, c); // キューに入ったマスを FRONTIER として色変更
			if (maze[nr][nc] != M_START && maze[nr][nc] != M_GOAL) maze[nr][nc] = M_FRONTIER;
			q.push(make_pair(nr, nc));
		}
	} return false;
}

// DFS探索
bool dfs(int r, int c, int gr, int gc, vector<vector<bool>>& visited)
{
	if (r == gr && c == gc)
	{
		//maze[r][c] = M_PATH;
		return true;
	}

	visited[r][c] = true;

	if (maze[r][c] != M_START && maze[r][c] != M_GOAL)
		maze[r][c] = M_VISITED;

	ClearDrawScreen();
	DrawBox(0, 0, 800, 600, WHITE, TRUE);
	showMaze();
	ScreenFlip();
	WaitTimer(20);

	// 画面更新(アニメーション)

	for (int i = 0; i < 4; i++)
	{
		int nr = r + dr[i];
		int nc = c + dc[i];

		if (maze[nr][nc] == M_WALL || maze[nr][nc] == M_PILLAR) continue;
		if (visited[nr][nc]) continue;

		if (dfs(nr, nc, gr, gc, visited))
		{
			if (maze[nr][nc] != M_START && maze[nr][nc] != M_GOAL)
				maze[nr][nc] = M_PATH;

			ClearDrawScreen();
			DrawBox(0, 0, 800, 600, WHITE, TRUE);
			showMaze();
			ScreenFlip();
			WaitTimer(30);

			return true;
		}
	}
	return false;
}