#include "gui.h"
#include "../model/tetris.h"

// C
#include <inttypes.h>   // for PRId64
#include <stddef.h>     // for size_t


/**
 * @file
 * @brief this is gui functionality
 */

static void openHighScoreFile()
{
    File f = openTextFile(highscoreFilePath);
    highscoreCount = readTextFile(f, highscoreBuffer, MAX_HIGHSCORE);
    closeFile(f);
}

static void saveHighScoreFile()
{
    File f = createTextFile(highscoreFilePath);
    writeTextFile(f, highscoreBuffer, highscoreCount);
    closeFile(f);
}

int qsort_compare(const void *a, const void *b)
{
    Long tmp1 = ((HighscoreItem *) a)->points;
    Long tmp2 = ((HighscoreItem *) b)->points;
    return (tmp2 - tmp1);
}

void clearNextCube(GdkRGBA col)
{
    for (int i = 0; i < 4; i++)
    {
        for (int j = 0; j < 4; j++)
        {
            gtk_color_chooser_set_rgba(GTK_COLOR_CHOOSER(cubeButtons[i][j]), &col);
        }
    }
}

void onPoints()
{
    //Long point = getPlayerPoints();
    char bufer[7];
    sprintf(bufer, "%"PRId64, getPlayerPoints());
    gtk_entry_set_text(GTK_ENTRY(points), bufer);
}

static void onNew(GtkWidget *widget, gpointer data)
{
    if (getState() == PLAY || getState() == PAUSE)
    {
        initBoard();
    } else
    {
        initBoard();
        gameLoop();
    }

}

static void onPause()
{
    if (getState() == NONE) return;
    if (getState() == PAUSE)
    {
        setState(PLAY);
        gameLoop();
        gtk_button_set_label(GTK_BUTTON(pauseButton), "Pause");
    }
    else
    {
        setState(PAUSE);
        gtk_button_set_label(GTK_BUTTON(pauseButton), "Unpause");
    }
}

static void onSave(GtkWidget *widget, gpointer data)
{
    setState(PAUSE);
    // save game
    GtkWidget *dialog;
    GtkFileChooserAction action = GTK_FILE_CHOOSER_ACTION_SAVE;
    GtkFileChooser *chooser;
    gint res;
    dialog = gtk_file_chooser_dialog_new("Save game", GTK_WINDOW(window), action, "Save", GTK_RESPONSE_ACCEPT, "Cancel",
                                         GTK_RESPONSE_CANCEL, NULL);
    chooser = GTK_FILE_CHOOSER(dialog);

    gtk_file_chooser_set_do_overwrite_confirmation(chooser, TRUE);

    res = gtk_dialog_run(GTK_DIALOG(dialog));
    if (res == GTK_RESPONSE_ACCEPT)
    {
        char *filename;
        byte buffer[SAVEGAME_SIZE]; // save is around 274 bytes
        filename = gtk_file_chooser_get_filename(chooser);
        saveGame(buffer, 3072);
        File f = createFile(filename);
        writeToFile(f, buffer, SAVEGAME_SIZE);
        closeFile(f);
        g_free(filename);
    }
    gtk_widget_destroy(dialog);
    onPause();
}

static void onLoad(GtkWidget *widget, gpointer data)
{
    setState(PAUSE);
    GtkWidget *dialog;
    GtkFileChooserAction action = GTK_FILE_CHOOSER_ACTION_OPEN;
    gint res;
    dialog = gtk_file_chooser_dialog_new("Load game", GTK_WINDOW(window), action, "Load", GTK_RESPONSE_ACCEPT, "Cancel",
                                         GTK_RESPONSE_CANCEL, NULL);
    res = gtk_dialog_run(GTK_DIALOG(dialog));
    if (res == GTK_RESPONSE_ACCEPT)
    {
        char *filename;
        byte buffer[SAVEGAME_SIZE];
        GtkFileChooser *chooser = GTK_FILE_CHOOSER(dialog);
        filename = gtk_file_chooser_get_filename(chooser);
        File f = openFile(filename);
        readFromFile(f, buffer, SAVEGAME_SIZE);
        int modified = 0;
        SavedGame s = readSavedGame(buffer, SAVEGAME_SIZE, 0, &modified, filename);
        closeFile(f);
        if (modified)
        {
            gtk_widget_destroy(dialog);
            GtkWidget *mDialog = gtk_message_dialog_new(GTK_WINDOW(window), GTK_DIALOG_DESTROY_WITH_PARENT, GTK_MESSAGE_ERROR,
                                                        GTK_BUTTONS_OK,
                                                        "Error occured while loading saved game: "
                                                                "File might have been tampered.\nLoading aborted");
            gtk_dialog_run(GTK_DIALOG(mDialog));
            gtk_widget_destroy(mDialog);
            g_free(filename);
            return;
        }
        loadGame(s);
        g_free(filename);
    }
    gtk_widget_destroy(dialog);
    setState(PLAY);
    gameLoop();
}

static void onHighScore(GtkWidget *widget, gpointer data)
{
    onPause();
    GtkWidget *content_area;
    highscoreDialog = gtk_dialog_new_with_buttons("Highscore", GTK_WINDOW(window), GTK_DIALOG_DESTROY_WITH_PARENT,
                                                  "Ok", GTK_RESPONSE_NONE, NULL);
    GtkTextBuffer *buffer;
    buffer = gtk_text_buffer_new(NULL);
    char buf[100];
    strcat(buf, " Highscore\n\n");
    g_locale_to_utf8(buf, -1, NULL, NULL, NULL);
    for (int i = 0; i < highscoreCount; i++)
    {

        char tmp[2];
        char tmp2[10];
        sprintf(tmp, "%d", i + 1);
        sprintf(tmp2, "%"PRId64, highscoreBuffer[i].points);
        g_locale_to_utf8(tmp, -1, NULL, NULL, NULL);
        g_locale_to_utf8(highscoreBuffer[i].name, -1, NULL, NULL, NULL);
        g_locale_to_utf8(tmp2, -1, NULL, NULL, NULL);
        strcat(buf, tmp);
        strcat(buf, " ");
        strcat(buf, highscoreBuffer[i].name);
        strcat(buf, " ");
        strcat(buf, tmp2);
        strcat(buf, "\n");
    }
    g_locale_to_utf8(buf, -1, NULL, NULL, NULL);
    gtk_text_buffer_set_text(buffer, buf, -1);

    highscoreTextView = gtk_text_view_new_with_buffer(buffer);
    gtk_text_view_set_editable(GTK_TEXT_VIEW(highscoreTextView), FALSE);
    gtk_text_view_set_cursor_visible(GTK_TEXT_VIEW(highscoreTextView), FALSE);
    gtk_widget_set_size_request(highscoreDialog, 300, 400);

    content_area = gtk_dialog_get_content_area(GTK_DIALOG(highscoreDialog));
    gtk_container_add(GTK_CONTAINER(content_area), highscoreTextView);
    gtk_container_set_border_width(GTK_CONTAINER(content_area), 15);
    g_signal_connect_swapped (highscoreDialog, "response", G_CALLBACK(gtk_widget_destroy), highscoreDialog);

    gtk_widget_show_all(highscoreDialog);
    gtk_dialog_run(GTK_DIALOG(highscoreDialog));
}

static void onExit(GtkWidget *widget, gpointer data)
{
    gtk_main_quit();
}

static gint keyboardCallback(GtkWidget *widget, GdkEventKey *event, gpointer data)
{
    if (getState() == LOSS || getState() == PAUSE || getState() == NONE) return FALSE;
    switch (event->keyval)
    {
        case GDK_KEY_Up:
            rotateBlock();
            break;
        case GDK_KEY_Down:
            if (validateBottom())
            {
                moveBlock(0, 1);
            }
            event->keyval = 0;
            break;
        case GDK_KEY_Left:
            moveBlock(-1, 0);
            event->keyval = 0;
            break;
        case GDK_KEY_Right:
            moveBlock(1, 0);
            event->keyval = 0;
            break;
        case GDK_KEY_Escape:
            onPause();
            event->keyval = 0;
            break;
    }
    return TRUE;
}

static void onButtonClick()
{ }

static void initMenu()
{
    pointsL = gtk_label_new("Points:");
    for (int i = 0; i < 4; i++)
    {
        for (int j = 0; j < 4; j++)
        {
            cubeButtons[i][j] = gtk_color_button_new();
            g_signal_connect(G_OBJECT(cubeButtons[i][j]), "button_press_event", G_CALLBACK(onButtonClick), NULL);
            gtk_grid_attach(GTK_GRID(cubeGrid), cubeButtons[i][j], i, j, 1, 1);
        }
    }
    points = gtk_entry_new();
    gtk_entry_set_max_length(GTK_ENTRY(points), 9);
    gtk_entry_set_text(GTK_ENTRY(points), "0");
    gtk_entry_set_has_frame(GTK_ENTRY(points), FALSE);
    gtk_editable_set_editable(GTK_EDITABLE(points), FALSE);
    g_signal_connect(G_OBJECT(points), "changed", G_CALLBACK(onPoints), NULL);

    newButton = gtk_button_new_with_label("New Game");
    g_signal_connect(G_OBJECT(newButton), "clicked", G_CALLBACK(onNew), NULL);

    pauseButton = gtk_button_new_with_label("Pause");
    g_signal_connect(G_OBJECT(pauseButton), "clicked", G_CALLBACK(onPause), NULL);

    saveButton = gtk_button_new_with_label("Save Game");
    g_signal_connect(G_OBJECT(saveButton), "clicked", G_CALLBACK(onSave), NULL);

    loadButton = gtk_button_new_with_label("Load Game");
    g_signal_connect(G_OBJECT(loadButton), "clicked", G_CALLBACK(onLoad), NULL);

    hsButton = gtk_button_new_with_label("Highscore");
    g_signal_connect(G_OBJECT(hsButton), "clicked", G_CALLBACK(onHighScore), NULL);

    exitButton = gtk_button_new_with_label("Exit");
    g_signal_connect(G_OBJECT(exitButton), "clicked", G_CALLBACK(onExit), NULL);
}

static void initBoardGUI()
{
    for (int i = 0; i < WIDTH; i++)
    {
        for (int j = 0; j < HEIGHT; j++)
        {
            boardButtons[i][j] = gtk_color_button_new();
            g_signal_connect(G_OBJECT(boardButtons[i][j]), "button_press_event", G_CALLBACK(onButtonClick), NULL);
            gtk_grid_attach(GTK_GRID(grid), boardButtons[i][j], i, j, 1, 1);
        }
    }
}

void insertHighscore(HighscoreItem item)
{
    if (highscoreCount >= MAX_HIGHSCORE && item.points >= highscoreBuffer[MAX_HIGHSCORE - 1].points)
    {
        highscoreBuffer[MAX_HIGHSCORE - 1] = item;
    } else if (highscoreCount < MAX_HIGHSCORE)
    {
        highscoreBuffer[highscoreCount++] = item;
    }
    qsort(highscoreBuffer, MAX_HIGHSCORE, sizeof(HighscoreItem), qsort_compare);
}

void onLoss()
{
    GtkWidget *content_area;
    lossDialog = gtk_message_dialog_new(window, GTK_DIALOG_DESTROY_WITH_PARENT, GTK_MESSAGE_INFO,
                                        GTK_BUTTONS_OK,
                                        "\t  You lost.\t\n Enter your name below:");
    content_area = gtk_dialog_get_content_area(GTK_DIALOG(lossDialog));
    highscoreText = gtk_entry_new();
    gtk_entry_set_max_length(GTK_ENTRY(highscoreText), 20);
    gtk_entry_set_text(GTK_ENTRY(points), "");
    gtk_entry_set_has_frame(GTK_ENTRY(highscoreText), FALSE);
    gtk_container_add(GTK_CONTAINER(content_area), highscoreText);
    gtk_container_set_border_width(GTK_CONTAINER(content_area), 10);

    gtk_widget_show_all(lossDialog);
    gtk_dialog_run(lossDialog);
    HighscoreItem it;
    memset(it.name, 0, sizeof(it.name));
    const gchar *txt = gtk_entry_get_text(GTK_ENTRY(highscoreText));
    strcpy(it.name, txt);
    gtk_widget_destroy(lossDialog);
    it.points = getPlayerPoints();
    insertHighscore(it);
}

void createWindow()
{
    window = gtk_window_new(GTK_WINDOW_TOPLEVEL);
    gtk_window_set_title(GTK_WINDOW(window), "Tetris");
    gtk_window_set_position(GTK_WINDOW(window), GTK_WIN_POS_CENTER);
    gtk_window_set_resizable(GTK_WINDOW(window), 0);
    gtk_container_set_border_width(GTK_CONTAINER(window), 10);
    g_signal_connect(G_OBJECT(window), "destroy", G_CALLBACK(gtk_main_quit), NULL);
    g_signal_connect(G_OBJECT(window), "key_press_event", G_CALLBACK(keyboardCallback), NULL);
    GtkWidget *box1 = gtk_box_new(GTK_ORIENTATION_VERTICAL, 0);
    GtkWidget *box2 = gtk_box_new(GTK_ORIENTATION_VERTICAL, 0);
    GtkWidget *pointsBox = gtk_box_new(GTK_ORIENTATION_VERTICAL, 0);
    gtk_container_set_border_width(GTK_CONTAINER(pointsBox), 15);
    GtkWidget *buttonsBox = gtk_box_new(GTK_ORIENTATION_VERTICAL, 0);
    gtk_container_set_border_width(GTK_CONTAINER(buttonsBox), 15);
    GtkWidget *finalBox = gtk_box_new(GTK_ORIENTATION_HORIZONTAL, 0);
    gtk_container_add(GTK_CONTAINER(window), finalBox);

    cubeGrid = gtk_grid_new();
    gtk_grid_set_row_spacing(GTK_GRID(cubeGrid), 0);
    gtk_grid_set_row_homogeneous(GTK_GRID(cubeGrid), TRUE);
    gtk_grid_set_column_spacing(GTK_GRID(cubeGrid), 0);
    gtk_grid_set_column_homogeneous(GTK_GRID(cubeGrid), TRUE);
    gtk_container_set_border_width(GTK_CONTAINER(cubeGrid), 15);

    initMenu();

    // create grid in box1
    grid = gtk_grid_new();
    gtk_grid_set_row_spacing(GTK_GRID(grid), 0);
    gtk_grid_set_row_homogeneous(GTK_GRID(grid), TRUE);
    gtk_grid_set_column_spacing(GTK_GRID(grid), 0);
    gtk_grid_set_column_homogeneous(GTK_GRID(grid), TRUE);
    gtk_box_pack_end(GTK_BOX(box1), grid, TRUE, TRUE, 0);

    initBoardGUI();

    // pack menu to box
    gtk_box_pack_start(GTK_BOX(pointsBox), cubeGrid, TRUE, FALSE, 1);
    gtk_box_pack_start(GTK_BOX(pointsBox), pointsL, TRUE, FALSE, 1);
    gtk_box_pack_start(GTK_BOX(pointsBox), points, TRUE, FALSE, 1);

    gtk_box_pack_start(GTK_BOX(buttonsBox), newButton, TRUE, FALSE, 1);
    gtk_box_pack_start(GTK_BOX(buttonsBox), pauseButton, TRUE, FALSE, 1);
    gtk_box_pack_start(GTK_BOX(buttonsBox), saveButton, TRUE, FALSE, 1);
    gtk_box_pack_start(GTK_BOX(buttonsBox), loadButton, TRUE, FALSE, 1);
    gtk_box_pack_start(GTK_BOX(buttonsBox), hsButton, TRUE, FALSE, 1);
    gtk_box_pack_start(GTK_BOX(buttonsBox), exitButton, FALSE, FALSE, 1);

    gtk_box_pack_start(GTK_BOX(box2), pointsBox, FALSE, FALSE, 1);
    gtk_box_pack_end(GTK_BOX(box2), buttonsBox, FALSE, FALSE, 1);

    // pack box1 and box2 to final displayed box
    gtk_box_pack_start(GTK_BOX(finalBox), box1, TRUE, FALSE, 0);
    gtk_box_pack_start(GTK_BOX(finalBox), box2, TRUE, FALSE, 0);
}

void run()
{
    openHighScoreFile();
    gtk_widget_show_all(window);
    gtk_main();
    saveHighScoreFile();
}