#include "Figure.h"

//#include <random>
#include <cstdlib>
#include <ctime>

Figure::Figure() {
    if (MixedFigure.size() > 0) return;

    MixedFigure.insert(MixedFigure.end(), ClassicFigure.begin(), ClassicFigure.end());
    MixedFigure.insert(MixedFigure.end(), PolyminoFigure.begin(), PolyminoFigure.end());
}

bool Figure::TryMove(Field& Cells, int deltaX, int deltaY) {
    int newRow = Row + deltaX;
    int newLine = Line + deltaY;
    for (int i = 0; i < Size; ++i) {
        if (not IsInBox(Form[i].x + newRow, Form[i].y + newLine, Cells)) return false;
        if (Cells[Form[i].x + newRow][Form[i].y + newLine]) return false;
    }
    return true;
}

int Figure::CountMoveDownMax(Field& Cells) {
    int count = 0;
    while (TryMove(Cells, 0, count + 1))
        count++;
    return count;
}

void Figure::Stop(Field &Cells) {
   for (int i = 0; i < Size; ++i)  
       Cells[Form[i].x + Row][Form[i].y + Line] = true;
}

bool Figure::IsIntersect(Field& Cells) {
    for (int i = 0; i < Size; ++i)
        if (Cells[Form[i].x + Row][Form[i].y + Line]) return true;

    return false;
}

void Figure::Spawn(int Line, int Row) {
    this->Line = Line;
    this->Row = Row;
}

void Figure::Generate(FigureSet set)
{
    srand(time(0));

    switch (set) {
    case classic:
        Type = rand() % (BeginPolymino - BeginClassic) + BeginAll;
        break;
    case polymino:
        Type = rand() % (EndAll - BeginPolymino) + BeginPolymino;
        break;
    case mixed:
        Type = rand() % (EndAll - BeginAll) + BeginAll;
        break;
    case random:
        Type = -1;
        break;
    }

    int matrixDim = GetMatrixDim();
    int index = 0;
    for (int i = 0; i < matrixDim; ++i)
        for (int j = 0; j < matrixDim; ++j) {
            if (not MixedFigure[Type][i][j]) continue;

            Form[index].x = i;//Row + j;
            Form[index].y = j;//Line + i;
            index++;
            }
                
    Size = index;  
}

std::array<Cell, 16> Copy;
void Figure::Rotate(Field &Cells) { 
 
    int matrixDim = GetMatrixDim();

    for (int i = 0; i < Size; ++i)
        Copy[i] = Form[i];

    for (int k = 0; k < Size; ++k){
        Copy[k].x = Form[k].y;
        Copy[k].y = matrixDim - 1 - Form[k].x;
    }
    
    for (int i = 0; i < Size; ++i) {
        const bool isInBox = Copy[i].x + Row < Cells.size() && Copy[i].y + Line < Cells[0].size();
        if (not isInBox || Cells[Copy[i].x + Row][Copy[i].y + Line]) return;
    }

    for (int i = 0; i < Size; ++i)
        Form[i] = Copy[i];        
}

unsigned char Figure::GetMatrixDim() {
    return Type == -1? 3 : MixedFigure[Type].size();
}

bool Figure::IsInBox(unsigned char x, unsigned char y, Field& Cells) {
    return  x < Cells.size() && y < Cells[0].size();
}
