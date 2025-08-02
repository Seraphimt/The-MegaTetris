#pragma once
#include <vector>
#include <string>
#include <array>

using Field = std::vector<std::vector<unsigned char>>;

const int FigureSize = 3;

const std::vector<Field> ClassicFigure
{
     { {1, 1},    {1, 1} } //rect

    ,{ {0, 0, 1}, {1, 1, 1}, {0, 0, 0} } //Ã
    ,{ {1, 1, 1}, {0, 0, 1}, {0, 0, 0} }
    ,{ {0, 0, 0}, {1, 1, 1}, {0, 0, 1} }	
    ,{ {0, 1, 0}, {1, 1, 0}, {0, 1, 0} }
    ,{ {1, 1, 0}, {0, 1, 1}, {0, 0, 0} }
    ,{ {0, 1, 1}, {1, 1, 0}, {0, 0, 0} }

    ,{ {0, 0, 0, 0}, {1, 1, 1, 1}, {0, 0, 0, 0}, {0, 0, 0, 0}  }
};

const std::vector<Field> PolyminoFigure
{
      { {0, 1, 0}, {1, 1, 1}, {0, 1, 0} } 
    , { {1, 0, 1}, {1, 1, 1}, {0, 0, 0} }
    , { {0, 0, 1}, {1, 1, 1}, {0, 0, 1} }
    , { {0, 0, 1}, {1, 1, 1}, {0, 1, 0} }
    , { {0, 1, 0}, {1, 1, 1}, {0, 0, 1} }
    , { {0, 0, 1}, {0, 0, 1}, {1, 1, 1} }
    , { {1, 1, 0}, {0, 1, 1}, {0, 0, 1} }
    , { {0, 0, 1}, {0, 1, 1}, {0, 1, 1} }
    , { {0, 1, 1}, {0, 1, 1}, {0, 0, 1} }
};

enum FigureSet { classic, polymino, mixed, random };
static constexpr std::string_view FigureSetName[4]{ "Classic", "Polimino", "Mixed", "Random" };
struct Cell {
    unsigned char x, y;
};

class Figure {
public:
    int Line;
    int Row;
    int Type;
    unsigned char Size;
    std::vector<Field> MixedFigure;
    std::array<Cell, 16> Form;

    Figure();

    bool TryMove(Field& Cells, int delta, int deltaY);
    int CountMoveDownMax(Field& Cells);
    void Stop(Field &Cells);
    bool IsIntersect(Field& Cells);

    void Spawn(int Line, int Row);
    void Generate(FigureSet set);

    void Rotate(Field &Cells);
    unsigned char GetMatrixDim();
private:
    
    bool IsInBox(unsigned char x, unsigned char y, Field& Cells);
private:
    const int BeginAll      = 0;
    const int BeginClassic  = BeginAll;
    const int BeginPolymino = std::size(ClassicFigure);
    const int EndAll        = std::size(ClassicFigure) + std::size(PolyminoFigure);

    int IndexOfSet;
    int IndexInSet;
};



