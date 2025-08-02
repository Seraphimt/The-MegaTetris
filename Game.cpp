#include "Game.h"

#include <chrono>
#include <random>
#include <iostream>
#include <fstream>


void Game::CreateRender() {
        Window = SDL_CreateWindow("Test lands", SDL_WINDOWPOS_UNDEFINED, SDL_WINDOWPOS_UNDEFINED, WINDOWS_WIDTH, CellsCountH * CellsSize, SDL_WINDOW_ALLOW_HIGHDPI);
       // if (Window == nullptr)
      //      std::cout << "Could not create window: " << SDL_GetError() << std::endl;
        Render = SDL_CreateRenderer(Window, -1, SDL_RENDERER_ACCELERATED | SDL_RENDERER_PRESENTVSYNC);
     //   if (Render == nullptr)
      //      std::cout << "SDL_CreateRenderer Error: " << SDL_GetError() << std::endl;

       // Ratio = 800 / 3;
        ImGui::CreateContext();
        ImGui::StyleColorsDark();
        ImGui::BeginTable;
        ImGui_ImplSDL2_InitForSDLRenderer(Window, Render);
        ImGui_ImplSDLRenderer2_Init(Render);

 }

void Game::RenderSquare(int x, int y, bool isShadow) {
    SDL_Rect rect{};
    rect.x = x * CellsSize; rect.y = y * CellsSize;
    rect.w = CellsSize; rect.h = CellsSize;

    //SDL_RenderDrawRect(Render, &rect);
    if (isShadow)
        SDL_RenderCopy(Render, TextureShadowFigure, NULL, &rect);
    else
        SDL_RenderCopy(Render, TextureFigure, NULL, &rect);
}

void Game::UpdateGraphic() {
    SDL_SetRenderDrawColor(Render, 255, 255, 255, 0);
    SDL_RenderClear(Render);

    for (int i = 0; i < CellsCountH; i++) {
        
        for (int j = 0; j < CellsCountW; j++) {
            if (Cells[j][i] % 21 == 0) continue;
            RenderSquare(j, i);
        }
        if (Cells[0][i] < 2) continue;

        for (int j = 0; j < CellsCountW; j++)
            Cells[j][i] -= 2;
        if (Cells[0][i] == 0)
            DeleteLine(i);
    }

    for (int i = 0; i < CurrentFigure->Size; ++i)
        RenderSquare(CurrentFigure->Form[i].x + CurrentFigure->Row, CurrentFigure->Form[i].y + CurrentFigure->Line + CountMoveDownMax, true);
  
    for (int i = 0; i < CurrentFigure->Size; ++i)
        RenderSquare(CurrentFigure->Form[i].x + CurrentFigure->Row, CurrentFigure->Form[i].y + CurrentFigure->Line);

    for (int i = 0; i < NextFigure->Size; ++i)
        RenderSquare(CellsCountW + NextFigure->Form[i].x + 1, NextFigure->Form[i].y + 8);

    SDL_SetRenderDrawColor(Render, 100, 0, 0, 0);
    for (int i = 0; i < CellsCountW + 1; ++i) 
        SDL_RenderDrawLine(Render, i * CellsSize, 0, i * CellsSize, CellsCountH * CellsSize);
    for (int i = 0; i < CellsCountH + 1; ++i) 
        SDL_RenderDrawLine(Render, 0, i * CellsSize, CellsCountW * CellsSize, i * CellsSize);
    
    UpdateGUI();

    if (IsPausing) ShowInnerMenu();

    SDL_RenderPresent(Render);
}

void Game::UpdateGUI() 
{
    ImGui_ImplSDLRenderer2_NewFrame();
    ImGui_ImplSDL2_NewFrame();
    ImGui::NewFrame();

    ImGui::SetNextWindowSize({(WINDOWS_WIDTH - FieldW) * 1.0f, InterfaceHeight });
    ImGui::SetNextWindowPos({FieldW * 1.0f, 0.0f});
    ImGui::Begin("Instruments");
    if (ImGui::Button("Restart")) 
        InitGameState();
    
    //ImGui::Checkbox("##rotateWorld", &IsRotateWorld);
    
    if (ImGui::BeginCombo("##set", FigureSetName[CurrentSet].data())) {
        for (int i = 0; i < std::size(FigureSetName); ++i) {
            const bool isSelected = (CurrentSet == i);
            if (ImGui::Selectable(FigureSetName[i].data(), isSelected))
                CurrentSet = static_cast<FigureSet>(i);
    
            // Set the initial focus when opening the combo
            // (scrolling + keyboard navigation focus)
            if (isSelected)
                ImGui::SetItemDefaultFocus();
        }
        ImGui::EndCombo();
    }
    
    const std::string sizeLabel = std::string("Size: ") + std::to_string(CellsSize);
    ImGui::Text(sizeLabel.c_str());
    if (ImGui::SliderInt("##cellseize", &CellsSize, StartCellSize - 5, StartCellSize + 5, "", 16)) 
        FieldW = CellsCountW * CellsSize;;
    
    const std::string sizeSpeed = std::string("Game speed: ") + std::to_string(GameSpeed);
    ImGui::Text(sizeSpeed.c_str());
    ImGui::SliderInt("##speed", &GameSpeed, StartGameSpeed - 5, StartGameSpeed + 5, "", 16);

    std::string lineCountText = "Line count: " + std::to_string(DeleteLineCount);
    ImGui::Text(lineCountText.c_str());

    ImGui::End();

    ImGui::Render();
    ImGui_ImplSDLRenderer2_RenderDrawData(ImGui::GetDrawData(), Render);
}

void Game::ShowInnerMenu() {
    ImGui_ImplSDLRenderer2_NewFrame();
    ImGui_ImplSDL2_NewFrame();
    ImGui::NewFrame();

    ImGui::SetNextWindowSize({ 200.0f, InterfaceHeight });
    ImGui::SetNextWindowPos({ (CellsCountH * CellsSize + 200) / 2.0f, (CellsCountW * CellsSize + InterfaceHeight) / 2 });
    ImGui::Begin("Pause");
    if (ImGui::Button("Restart")) 
        InitGameState();

    //ImGui::Checkbox("##rotateWorld", &IsRotateWorld);

    if (ImGui::BeginCombo("##set", FigureSetName[CurrentSet].data())) {
        for (int i = 0; i < std::size(FigureSetName); ++i) {
            const bool isSelected = (CurrentSet == i);
            if (ImGui::Selectable(FigureSetName[i].data(), isSelected))
                CurrentSet = static_cast<FigureSet>(i);

            // Set the initial focus when opening the combo
            // (scrolling + keyboard navigation focus)
            if (isSelected)
                ImGui::SetItemDefaultFocus();
        }
        ImGui::EndCombo();
    }

    const std::string sizeLabel = std::string("Size: ") + std::to_string(CellsSize);
    ImGui::Text(sizeLabel.c_str());
    if (ImGui::SliderInt("##cellseize", &CellsSize, StartCellSize - 5, StartCellSize + 5, "", 16)) 
        FieldW = CellsCountW * CellsSize;;
    
    const std::string sizeSpeed = std::string("Game speed: ") + std::to_string(GameSpeed);
    ImGui::Text(sizeSpeed.c_str());
    ImGui::SliderInt("##speed", &GameSpeed, StartGameSpeed - 5, StartGameSpeed + 5, "", 16);

    ImGui::End();

    ImGui::Render();
    ImGui_ImplSDLRenderer2_RenderDrawData(ImGui::GetDrawData(), Render);
}

int Game::HandleInput() {
    SDL_Event windowEvent;

    while (SDL_PollEvent(&windowEvent)) {
        ImGui_ImplSDL2_ProcessEvent(&windowEvent);

        switch (windowEvent.type) {
        case SDL_QUIT: return 1;

       // case SDL_MOUSEBUTTONDOWN: {
       //     if (windowEvent.button.button == SDL_BUTTON_RIGHT) {
       //         IsPausing = !IsPausing;                
       //     }
       //     break;
       // }
        case SDL_KEYDOWN:
        {
            if (   windowEvent.key.keysym.sym == SDLK_LEFT
                && CurrentFigure->TryMove(Cells, -1, 0)){
                --CurrentFigure->Row;
                CountMoveDownMax = CurrentFigure->CountMoveDownMax(Cells);
                }
            if (   windowEvent.key.keysym.sym == SDLK_RIGHT
                && CurrentFigure->TryMove(Cells, +1, 0)){
                ++CurrentFigure->Row;
                CountMoveDownMax = CurrentFigure->CountMoveDownMax(Cells);
                }
            if (windowEvent.key.keysym.sym == SDLK_UP) {
                if (IsRotateWorld)
                    RotateWorld();
                else
                    CurrentFigure->Rotate(Cells);
                CountMoveDownMax = CurrentFigure->CountMoveDownMax(Cells);
            }
            if (windowEvent.key.keysym.sym == SDLK_DOWN)
                TempGameSpeed = GameSpeed + TempGameSpeedDelta;

            if (windowEvent.key.keysym.sym == SDLK_ESCAPE) {
                IsPausing = !IsPausing;
                if (IsPausing)
                    ShowInnerMenu();
            }
            break;
        }
        case SDL_KEYUP:
            if (windowEvent.key.keysym.sym == SDLK_DOWN)
                TempGameSpeed = -1;
        }
    }
    //if (ReadMouseState()) MouseClick();

    return 0;
}

Game::~Game() {
    //destroy texture? TextureShadowFigure
    SDL_DestroyRenderer(Render);
    SDL_DestroyWindow(Window);

    delete CurrentFigure;
    delete NextFigure;
}

void Game::LoadAllTextures() {
    TextureFigure = LoadTexture("Images/Figure.jpg");
    TextureShadowFigure = LoadTexture("Images/Shadow.jpg");
}

void Game::DeleteFullLine() {
    for (int i = 0; i < CellsCountH; i++) {
        bool isFull = true;
        for (int j = 0; j < CellsCountW; j++) 
            if (!Cells[j][i]) {
                isFull = false;
                break;
            }
        if (isFull) MarkForDeleted(i);
    }
}

void Game::MarkForDeleted(int Line) {
    for (int i = 0; i < CellsCountW; i++)
        Cells[i][Line] = DeletedFlashTime;
}

void Game::DeleteLine(int Line) {
    for (int i = 0; i < CellsCountW; i++)
        for (int j = Line; j > 0; j--)
            Cells[i][j] = Cells[i][j - 1];

    for (int i = 0; i < CellsCountW; i++)
        Cells[i][0] = false;
    ++DeleteLineCount;
}

void Game::SpawnFigure() 
{
    std::swap(CurrentFigure, NextFigure);
    NextFigure->Generate(CurrentSet);

    int x = IsRotateWorld ? CellsCountW / 2 - 1 : 0;
    CurrentFigure->Spawn(x, CellsCountW / 2 - 1);
    CountMoveDownMax = CurrentFigure->CountMoveDownMax(Cells);
}

void Game::InitGameState() {
    InitCells();

    //Seed = unsigned(std::time(0));
    //std::srand(Seed);

    CurrentFigure->Generate(CurrentSet);
    NextFigure->Generate(CurrentSet);
    SpawnFigure();

    IsGameOver = false;
    DeleteLineCount = 0;
}

void Game::InitCells() {
    Cells.clear();

    for (int i = 0; i < CellsCountW; i++) {
        Cells.push_back(std::vector<unsigned char>());

        for (int j = 0; j < CellsCountH; j++) 
            Cells[i].push_back(0);
    }
}

void Game::UpdateCells() {
    if (CurrentFigure->TryMove(Cells, 0, +1)) {
        ++CurrentFigure->Line;
        CountMoveDownMax = CurrentFigure->CountMoveDownMax(Cells);
        return;
    }
   
    CurrentFigure->Stop(Cells);
    DeleteFullLine();

    SpawnFigure();

    if (CurrentFigure->IsIntersect(Cells)) 
        IsGameOver = true;  
}

void Game::Run() 
{
    CurrentFigure = new Figure;
    NextFigure = new Figure;

    InitGameState();
    CreateRender();
    LoadAllTextures();
    LoadToFile();

    IsPausing = false;

    UpdateGraphic();

    //SDL_Event windowEvent;
    int result = 0;

    auto now = std::chrono::system_clock::now();
    std::chrono::duration<double> duration;
    double elapsed = 0;
    while (result == 0) {
        now = std::chrono::system_clock::now();
        result = HandleInput();
        UpdateGraphic(); 

        duration = std::chrono::system_clock::now() - now;
        elapsed += duration.count();

        int gameSpeed = TempGameSpeed > 0 ? TempGameSpeed: GameSpeed;

        if (!IsPausing && elapsed > UpdateTime / gameSpeed) {
            if (IsGameOver) {
                IsPausing = true;
                InitGameState();
            }
            else {
                UpdateCells();
                elapsed = 0;
            }
        }   
    }
    //Quit();
    SaveToFile();
}

void Game::RotateWorld() {
    auto copy = Cells;
    for (int i = 0; i < CellsCountH; ++i)
        for (int j = 0; j < CellsCountH; ++j)
            Cells[i][j] = copy[j][CellsCountH - 1 - i];
}

SDL_Texture* Game::LoadTexture(std::string FileName) {
    SDL_Texture* texture = IMG_LoadTexture(Render, FileName.c_str());
    //if (texture == nullptr) {
    //	std::cout << SDL_GetError() << std::endl;
    //	return nullptr;
    //}
    return texture;
}

double Game::ParseLine(std::string Line) {
    size_t begin = Line.find("=");
    size_t end = Line.find("--");
    if (end < 0) end = Line.length();

    Line = Line.substr(begin + 1, end - begin - 1);
    double result = std::stod(Line);//agtung!!!
    return result;
}

void Game::SaveToFile() {
    std::ofstream out("Save.txt", std::ios::out | std::ios::binary);
    if (not out.is_open()) return;
    
    std::string buf;
    buf.reserve(CellsCountW * CellsCountH);
    for (int i = 0; i < CellsCountW; ++i)
        for (int j = 0; j < CellsCountH; ++j)
            buf += Cells[i][j];
    out << buf;
    out.close();
}

void Game::LoadToFile() {
    std::ifstream in("Save.txt", std::ios::in | std::ios::binary);
    if (in.is_open() == false) throw "Not found Settings.txt";
   
    std::string buf;
    buf.reserve(CellsCountW * CellsCountH);
    std::string line;
    std::getline(in, buf);

    for (int i = 0; i < CellsCountW; ++i)
        for (int j = 0; j < CellsCountH; ++j)
            Cells[i][j] = buf[i * CellsCountW + j];
    
    in.close();
}

void Game::LoadSettingsFromTXT() {
    try {
        std::ifstream inputStream("Images/Settings.txt");

        if (inputStream.is_open() == false) throw "Not found Settings.txt";

        std::vector<double> settings;
        std::string line;
        while (std::getline(inputStream, line)) {
            settings.push_back(ParseLine(line));
        }
        inputStream.close();
        //UpdateTime = settings[0];


    }
    catch (std::string str) {
        //
    }

}

void Game::SaveSeedtoFile() {
    std::ofstream out("Images/Seed.txt", std::ios::out | std::ios::binary);
    //if (out.is_open()) 
    //	out.write((char*)CellsSeed, CellsCount* CellsCount);

    out.close();
}

void Game::LoadSeedtoFile() {
    std::ifstream in("Images/Seed.txt", std::ios::in | std::ios::binary);;
    //if (in.is_open())
    //	in.read((char*)Cells, CellsCount * CellsCount);

    in.close();
}