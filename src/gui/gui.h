#pragma once
#ifndef GUI_H_INCLUDED
#define GUI_H_INCLUDED

#include <gtk/gtk.h>
#include "../notche.h"

/**
 * Board grid width
 */
#define WIDTH 10

/**
 * Board grid height
 */
#define HEIGHT 20

/**
 * Maximum number of highscore items
 */
#define MAX_HIGHSCORE 10

/**
 * GUI variables
 */
static GtkWidget *grid; // grid
static GtkWidget *pointsL; // gtk label for points("Points:")
static GtkWidget *points; // points count field
static GtkWidget *newButton; // newgame
static GtkWidget *pauseButton; // pause
static GtkWidget *saveButton; // save
static GtkWidget *loadButton; // load
static GtkWidget *hsButton; // highscore
static GtkWidget *exitButton; // exit
GtkButton *boardButtons[WIDTH][HEIGHT]; // references to board buttons
GtkButton *cubeButtons[4][4]; // references to next cube buttons
static GtkWidget *cubeGrid; // grid containing cube buttons
static GtkWidget *lossDialog; // loss dialog
static GtkWidget *highscoreDialog; // highscore dialog
static GtkWidget *window; // parent window
static GtkWidget *highscoreText;
static GtkWidget *highscoreTextView;

/**
 * Path to highscore file
 */
static const char *highscoreFilePath = "highscore";

/**
 * Highscore items buffer, record contains: lp name points
 */
HighscoreItem highscoreBuffer[MAX_HIGHSCORE];

/**
 * Actual number of highscore items(it might be <= 10)
 */
static Int highscoreCount = 0;


/**
 * Initializes colors used in blocks painting
 */
void initColors();

/**
 * Clears area occupied by next cube coordinates
 */
void clearNextCube(GdkRGBA col);

/**
 * Points callback - displays current amount of points
 */
void onPoints();

/**
 * Loss callback - displays dialog on loss
 */
void onLoss();

/**
 * Inserts highscoreitem to highscore buffer then sorts it
 */
void insertHighscore(HighscoreItem item);

/**
 * Creates window
 */
void createWindow();

/**
 * Runs gtk main app
 */
void run();

// invisible from the outside

/**
 * Opens high score file
 */
// static void openHighScoreFile();

/**
 * New game button callback
 */
// static void onNew(GtkWidget *widget, gpointer data);

/**
 * Pause game button callback
 */
// static void onPause();

/**
 * Save game button callback
 */
// static void onSave(GtkWidget *widget, gpointer data);

/**
 * Load game button callback
 */
// static void onLoad(GtkWidget *widget, gpointer data);

/**
 * Highscore button callback
 */
// static void onHighScore(GtkWidget *widget, gpointer data);

/**
 * Exit button callback
 */
// static void onExit(GtkWidget *widget, gpointer data);

/**
 * Keyboard callback
 */
// static gint keyboardCallback(GtkWidget *widget, GdkEventKey *event, gpointer data);

/**
 * Empty callback - prevents clicking on gtk_color_buttons
 */
// static void onButtonClick();

/**
 * Initialise game menu gui
 */
// static void initMenu();

/**
 * Initialize game board gui
 */
// static void initBoardGUI();

#endif
