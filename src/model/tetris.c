#include "tetris.h"

/**
 * @file
 * @brief this is tetris model
 */

int randInRange(int min, int max)
{
    return rand() % (max - min + 1) + min;
}

void spawnBlock()
{
    for (int i = 0; i < 4; i++)
    {
        int xpos = currentBlock.blocks[i].x;
        int ypos = currentBlock.blocks[i].y;
        board[xpos][ypos] = currentBlock.type;
    }
}

void initColors()
{
    IfigureColor.alpha = 1.0;
    IfigureColor.red = 0.39;
    IfigureColor.green = 0.89;
    IfigureColor.blue = 1.0;

    JfigureColor.alpha = 1.0;
    JfigureColor.red = 0.0;
    JfigureColor.green = 0.0;
    JfigureColor.blue = 1.0;

    LfigureColor.alpha = 1.0;
    LfigureColor.red = 0.76;
    LfigureColor.green = 0.4;
    LfigureColor.blue = 0.0;

    TfigureColor.alpha = 1.0;
    TfigureColor.red = 0.58;
    TfigureColor.green = 0.0;
    TfigureColor.blue = 1.0;

    OfigureColor.alpha = 1.0;
    OfigureColor.red = 1.0;
    OfigureColor.green = 1.0;
    OfigureColor.blue = 0.0;

    ZfigureColor.alpha = 1.0;
    ZfigureColor.red = 1.0;
    ZfigureColor.green = 0.0;
    ZfigureColor.blue = 0.0;

    SfigureColor.alpha = 1.0;
    SfigureColor.red = 0.0;
    SfigureColor.green = 1.0;
    SfigureColor.blue = 0.0;

    blankColor.alpha = 1.0;
    blankColor.red = 0.933333;
    blankColor.green = 0.933333;
    blankColor.blue = 0.925490;
}

void initBoard()
{
    for (int x = 0; x < BOARD_WIDTH; x++)
    {
        for (int y = 0; y < BOARD_HEIGHT; y++)
        {
            board[x][y] = EMPTY;
        }
    }
    initColors();
    playerPoints = 0;
    clearedLineCount = 0;
    gameState = PLAY;

    currentBlock = generateNext();
    do
    {
        nextBlock = generateNext();
    } while (currentBlock.type == nextBlock.type);
    drawBoardN();
    drawCurrentBlock();
    drawNextBlock();
}

GdkRGBA getPixColor(int x)
{
    switch (x)
    {
        case EMPTY:
            return blankColor;
        case ICOLOR:
            return IfigureColor;
        case JCOLOR:
            return JfigureColor;
        case LCOLOR:
            return LfigureColor;
        case TCOLOR:
            return TfigureColor;
        case OCOLOR:
            return OfigureColor;
        case SCOLOR:
            return SfigureColor;
        case ZCOLOR:
            return ZfigureColor;
    }
}

State getState()
{
    return gameState;
}

void setState(State s)
{
    gameState = s;
}

Long getPlayerPoints()
{
    return playerPoints;
}

Block getCurrentBlock()
{
    return currentBlock;
}

Block getNextBlock()
{
    return nextBlock;
}

int saveGame(byte buffer[], Int bufferSize)
{
    SavedGame s;
    // points and board
    s.points = playerPoints;
    for (int i = 0; i < BOARD_WIDTH; i++)
    {
        for (int j = 0; j < BOARD_HEIGHT; j++)
        {
            s.board[i][j] = board[i][j];
        }
    }

    // date and time
    time_t rawTime;
    struct tm *timeinfo;
    time(&rawTime);
    timeinfo = localtime(&rawTime);
    s.time.hour = timeinfo->tm_hour;
    s.time.min = timeinfo->tm_min;
    s.time.sec = timeinfo->tm_sec;
    s.date.day = timeinfo->tm_mday;
    s.date.month = timeinfo->tm_mon;
    s.date.year = timeinfo->tm_year;
    s.currentBlock = currentBlock;
    s.nextBlock = nextBlock;
    writeSave(buffer, bufferSize, 0, s);

    return 1;
}

int loadGame(SavedGame s)
{
    initBoard();
    for (int i = 0; i < BOARD_WIDTH; i++)
    {
        for (int j = 0; j < BOARD_HEIGHT; j++)
        {
            board[i][j] = s.board[i][j];
        }
    }
    playerPoints = s.points;
    currentBlock = s.currentBlock;
    nextBlock = s.nextBlock;
    drawBoardN();
    drawCurrentBlock();
    drawNextBlock();
    return 1;
}

void moveDownARow(int row)
{
    for (int x = 0; x < BOARD_WIDTH; x++)
        for (int y = row - 1; y > 0; y--)
        {
            board[x][y + 1] = board[x][y];
        }
}

int isNotEmpty(int x)
{
    for (int i = 0; i < BOARD_WIDTH; i++)
    {
        if (board[i][x] == EMPTY) return 0;
    }
    return 1;
}

int checkForClear()
{
    int found = 0;
    for (int i = BOARD_HEIGHT - 1; i > 0; i--)
    {
        if (isNotEmpty(i))
        {
            found = i;
            break;
        }
    }
    return found;
}

int updateBottom()
{
    if (!checkForClear()) return 0;
    int i = 0;
    int check = 0;

    while ((check = checkForClear()) != 0 && i < 4) // can clear max 4 lines
    {
        moveDownARow(check);
        // add points
        playerPoints += POINTS_FOR_LINE;
        // increase line count
        clearedLineCount++;
        i++;
        if (clearedLineCount >= 10) // increase speed
        {
            clearedLineCount = 0;
            if (currentLevel < LEVEL_COUNT) currentLevel++;
            playerPoints += BONUS_POINTS * currentLevel;
        }
    }
    if (i == 4) playerPoints += BONUS_POINTS; // bonus for 4 clear
    return 1;
}

void drawBoardN()
{
    for (int x = 0; x < BOARD_WIDTH; x++)
    {
        for (int y = 0; y < BOARD_HEIGHT; y++)
        {
            GdkRGBA color = getPixColor(board[x][y]);
            gtk_color_chooser_set_rgba(GTK_COLOR_CHOOSER(boardButtons[x][y]), &color);
        }
    }
}

void drawCurrentBlock()
{
    GdkRGBA color = getPixColor(currentBlock.type);
    for (int i = 0; i < 4; i++)
    {
        int xpos = currentBlock.blocks[i].x;
        int ypos = currentBlock.blocks[i].y;
        gtk_color_chooser_set_rgba(GTK_COLOR_CHOOSER(boardButtons[xpos][ypos]), &color);
    }
}

void drawNextBlock()
{
    int xshift = nextBlock.origin.x;
    int yshift = nextBlock.origin.y;
    GdkRGBA color = getPixColor(nextBlock.type);
    clearNextCube(blankColor);
    for (int i = 0; i < 4; i++)
    {
        int xpos = nextBlock.blocks[i].x - xshift + 1;
        int ypos = nextBlock.blocks[i].y - yshift + 1;
        gtk_color_chooser_set_rgba(GTK_COLOR_CHOOSER(cubeButtons[xpos][ypos]), &color);
    }
}

void eraseCurrentBlock()
{
    for (int i = 0; i < 4; i++)
    {
        int xpos = currentBlock.blocks[i].x;
        int ypos = currentBlock.blocks[i].y;
        gtk_color_chooser_set_rgba(GTK_COLOR_CHOOSER(boardButtons[xpos][ypos]), &blankColor);
    }
}

// check loss, then move along
int updateBoard()
{
    for (int i = 0; i < BOARD_WIDTH; i++)
    {
        if (board[i][0] != EMPTY)
        {
            gameState = LOSS;
            return -1;
        } // -1 loss
    }
    // no loss, check if clear
    return updateBottom();
}

Block generateNext()
{
    Block b;
    int x = randInRange(0, 6);
    switch (x)
    {
        case 0:
            b.type = IFigureE;
            b.blocks[0].x = 5;
            b.blocks[0].y = 0;
            b.blocks[1].x = 5;
            b.blocks[1].y = 1;
            b.blocks[2].x = 5;
            b.blocks[2].y = 2;
            b.blocks[3].x = 5;
            b.blocks[3].y = 3;
            b.origin.x = b.blocks[1].x;
            b.origin.y = b.blocks[1].y;
            break;
        case 1:
            b.type = JFigureE;
            b.blocks[0].x = 5;
            b.blocks[0].y = 0;
            b.blocks[1].x = 5;
            b.blocks[1].y = 1;
            b.blocks[2].x = 5;
            b.blocks[2].y = 2;
            b.blocks[3].x = 4;
            b.blocks[3].y = 2;
            b.origin.x = b.blocks[1].x;
            b.origin.y = b.blocks[1].y;
            break;
        case 2:
            b.type = LFigureE;
            b.blocks[0].x = 5;
            b.blocks[0].y = 0;
            b.blocks[1].x = 5;
            b.blocks[1].y = 1;
            b.blocks[2].x = 5;
            b.blocks[2].y = 2;
            b.blocks[3].x = 6;
            b.blocks[3].y = 2;
            b.origin.x = b.blocks[1].x;
            b.origin.y = b.blocks[1].y;
            break;
        case 3:
            b.type = TFigureE;
            b.blocks[0].x = 5;
            b.blocks[0].y = 0;
            b.blocks[1].x = 4;
            b.blocks[1].y = 0;
            b.blocks[2].x = 6;
            b.blocks[2].y = 0;
            b.blocks[3].x = 5;
            b.blocks[3].y = 1;
            b.origin.x = b.blocks[0].x;
            b.origin.y = b.blocks[0].y;
            break;
        case 4:
            b.type = OFigureE;
            b.blocks[0].x = 5;
            b.blocks[0].y = 0;
            b.blocks[1].x = 4;
            b.blocks[1].y = 0;
            b.blocks[2].x = 4;
            b.blocks[2].y = 1;
            b.blocks[3].x = 5;
            b.blocks[3].y = 1;
            b.origin.x = b.blocks[1].x;
            b.origin.y = b.blocks[1].y;
            break;
        case 5:
            b.type = SFigureE;
            b.blocks[0].x = 5;
            b.blocks[0].y = 0;
            b.blocks[1].x = 6;
            b.blocks[1].y = 0;
            b.blocks[2].x = 5;
            b.blocks[2].y = 1;
            b.blocks[3].x = 4;
            b.blocks[3].y = 1;
            b.origin.x = b.blocks[2].x;
            b.origin.y = b.blocks[2].y;
            break;
        case 6:
            b.type = ZFigureE;
            b.blocks[0].x = 5;
            b.blocks[0].y = 0;
            b.blocks[1].x = 4;
            b.blocks[1].y = 0;
            b.blocks[2].x = 5;
            b.blocks[2].y = 1;
            b.blocks[3].x = 6;
            b.blocks[3].y = 1;
            b.origin.x = b.blocks[2].x;
            b.origin.y = b.blocks[2].y;
            break;
    }
    return b;
}

int isInside(int x, int y)
{
    for (int i = 0; i < 4; i++)
    {
        if (currentBlock.blocks[i].x == x && currentBlock.blocks[i].y == y) return 1;
    }
    return 0;
}

int validatePosition(int x, int y)
{
    for (int i = 0; i < 4; i++)
    {
        int xpos = currentBlock.blocks[i].x + x;
        int ypos = currentBlock.blocks[i].y + y;
        if (xpos < 0 || xpos >= BOARD_WIDTH) return 0;
        if (!isInside(xpos, ypos))
        {
            if (board[xpos][ypos] != EMPTY) return 0;
        }
    }
    return 1;
}

int validateBottom()
{
    for (int i = 0; i < 4; i++)
    {
        int xpos = currentBlock.blocks[i].x;
        int ypos = currentBlock.blocks[i].y + 1;
        if (ypos >= BOARD_HEIGHT) return 0;
        if (!isInside(xpos, ypos))
        {
            if (board[xpos][ypos] != EMPTY) return 0;
        }
    }
    return 1;
}

int moveBlock(int x, int y)
{
    pos newPos[4];
    if (validatePosition(x, y))
    {
        for (int i = 3; i >= 0; i--)
        {
            newPos[i].x = currentBlock.blocks[i].x + x;
            newPos[i].y = currentBlock.blocks[i].y + y;
        }
        eraseCurrentBlock();
        memcpy(currentBlock.blocks, newPos, sizeof(currentBlock.blocks));
        currentBlock.origin.x += x;
        currentBlock.origin.y += y;
    }
    drawCurrentBlock();
    return 1;
}

int canRotate()
{
    for (int i = 3; i >= 0; i--)
    {
        int xprev = currentBlock.blocks[i].x;
        int yprev = currentBlock.blocks[i].y;
        int tmpX = xprev - currentBlock.origin.x;
        int tmpY = yprev - currentBlock.origin.y;
        //rotation clockwise
        int newX = -tmpY;
        int newY = tmpX;
        //translation back
        newX += currentBlock.origin.x;
        newY += currentBlock.origin.y;
        if (newX < 0 || newX >= BOARD_WIDTH) return 0;
        if (newY < 0 || newY >= BOARD_HEIGHT) return 0;
        if (!isInside(newX, newY) && board[newX][newY] != EMPTY) return 0;
    }
    return 1;
}

int rotateBlock()
{
    if (currentBlock.type == OFigureE) return 0; // nie musimy, gdy mamy kwadrat
    if (!canRotate()) return 0;
    pos newPos[4];
    for (int i = 3; i >= 0; i--)
    {
        int xprev = currentBlock.blocks[i].x;
        int yprev = currentBlock.blocks[i].y;
        // translation to the origin
        int tmpX = xprev - currentBlock.origin.x;
        int tmpY = yprev - currentBlock.origin.y;
        //rotation counter-clockwise
        newPos[i].x = -tmpY;
        newPos[i].y = tmpX;
        //translation back
        newPos[i].x += currentBlock.origin.x;
        newPos[i].y += currentBlock.origin.y;
    }
    eraseCurrentBlock();
    memcpy(currentBlock.blocks, newPos, sizeof(currentBlock.blocks));
    drawCurrentBlock();
    return 1;
}

void moveDown()
{
    if (!validateBottom())
    {
        spawnBlock();
        updateBoard();
        currentBlock = nextBlock;
        nextBlock = generateNext();
        drawBoardN();
        drawCurrentBlock();
        drawNextBlock();
    } else
    {
        moveBlock(0, 1);
    }
    onPoints();
}

int gameLoop()
{
    if (gameState != LOSS && gameState != PAUSE)
    {
        timer = g_timeout_add(gameSpeeds[currentLevel], (GSourceFunc) gameLoop, NULL); // time in millis
        moveDown();
    } else
    {
        if (gameState == LOSS)
        {
            onLoss();
        }
    }
    return FALSE;
}
