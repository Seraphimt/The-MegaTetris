#pragma once

#include <string>
#include <vector>
#include <memory>

#include <SDL.h>
#include <SDL_video.h>
#include <SDL_image.h>

#include "imgui.h"
#include "imgui_impl_sdl2.h"
#include "imgui_impl_sdlrenderer2.h"

#include "Figure.h"

const int WINDOWS_WIDTH = 1100;
const int WINDOWS_HEIGHT = 805;

class Game {
private:
	SDL_Window* Window;
	SDL_Window* Window2;
	SDL_Renderer* Render;
	SDL_Texture* TextureFigure;
	SDL_Texture* TextureShadowFigure;

	const float InterfaceHeight = 200.0f;
	
	void CreateRender();
	void RenderSquare(int x, int y, bool isShadow = false);
	SDL_Texture* LoadTexture(std::string FileName);
	void LoadAllTextures();
	void UpdateGraphic();
	void UpdateGUI();
	//ImGuiIO TestIO;
	int HandleInput();
	void InitGameState();
private:
	const int StartCellSize = 30;
	int CellsSize = StartCellSize;
	int CellsCountW = 20;
	int CellsCountH = 20;
	int FieldW = CellsCountW * CellsSize;
	unsigned int Seed;
	Field Cells;
	Figure *CurrentFigure;
	Figure* NextFigure;
	FigureSet CurrentSet = FigureSet::classic;

	int DeleteLineCount;
	void DeleteFullLine();
	void MarkForDeleted(int Line);
	void DeleteLine(int Line);

	void SpawnFigure();
	void InitCells();
	void UpdateCells();

	void ShowInnerMenu();
private:
	bool IsRotateWorld = false;
	void RotateWorld();
private:
	bool IsPausing;
	bool IsGameOver;
private:
	const double UpdateTime = 1.5;
	const int StartGameSpeed = 6;
	const int TempGameSpeedDelta = 10;
	const int DeletedFlashTime = 100;

	int GameSpeed = StartGameSpeed;
	int TempGameSpeed = -1;

	int CountMoveDownMax = 0;
private:
	void SaveToFile();
	void LoadToFile();

	void LoadSettingsFromTXT();
	double ParseLine(std::string Line);

	void SaveSeedtoFile();
	void LoadSeedtoFile();
public:
	void Run();
	
	~Game();

};

