#include <gtk/gtk.h> //GUI library to call out new window
// #include <gst/gst.h>
// hi
// Music libery header & its delcaration/functions*******************************/
#define MINIAUDIO_IMPLEMENTATION
#include "miniaudio.h"

ma_engine engine;
ma_sound main_menu_music;  // Object to store main menu music
ma_sound easy_music;       // Object to store easy music
ma_sound hard_music;       // Object to store normal music
ma_sound impossible_music; // Object to store impossible music
ma_sound you_win_music;    // Object to store You win music
ma_sound you_lose_music;   // Object to store You lose music
ma_sound draw_music;       // Object to store draw music
ma_sound button_music;     // Object to store button pressed music
ma_sound click_music;      // Object to store choice click music

void play_music(ma_sound *music);
void play_sound_effect(ma_sound *music);
void init_audio();
void cleanup_audio();
void stop_all_music();
void mute_music();
/*********************************************************************************/

// ML AI using Logistic Regression Model Header************************************/
#include "tictaktoe_ml.h"
int MLAIActive = 0; // Variable to check if want to use the ML AI or MinMax AI. Default Value = 0, False
void MLAImove();
/*********************************************************************************/

#define SIZE 3 // Size of the Tic Tac Toe grid (3x3)

// Global Variables Declaration
GtkWidget *buttons[SIZE][SIZE]; // 2D array to store the buttons for the Tic Tac Toe grid
GtkWidget *label;               // Label to display the current player's turn
GtkWidget *mainMenu;            // Define the main menu window
GtkWidget *diffMenu;            // Define the difficulty select window
GtkWidget *gameWindow;          // Define the game window
GtkWidget *grid;                // Define the grid for the Tic Tac Toe buttons
GtkWidget *create_board2P();    // Game board for 2Player mode
GtkWidget *create_board1P();    // Game board for 1Player mode
int board[SIZE][SIZE];          // 2D array store the state of the game (0 for empty, 1 for player 1, 2 for player 2)
int currentPlayer;              // Track the current player (1 or 2)
int game_active;                // Flag to indicate if the game is active (1) or over (0)
static int is_dark_mode = 0;    // Global variable to track dark mode state
static int win = 0;

GtkWidget *scoreboard; // Text line to display Player Tie Player
                       //                        {0}  {2}  {3}
int score[3];          // Variable to keep track of the score in the session. 0 = Player 1 score, 1 = Player 2 score, 2 = Tie score
int availmoves[9];     // Array to store the flattened index of empty spaces for the RNG
int *choiceptr;        // Pointer variable for difficulty select
int choice = 0;        // Variable for difficlty select (0 = Main Menu, 1 = Easy, 3 = Hard, 4 = Impossible)
int is_muted = 0;      // Variable to mute music (0 = not muted, 1 = muted)
int *is_muted_ptr;     // Pointer variable for mute music variable

// Function Declaration
void init_game();                                                         // Initialize the game
void board_button_clicked2P(GtkWidget *button, gpointer data);            // When two player mode board button is clicked
void board_button_clicked1P(GtkWidget *xoButton, gpointer data);          // When one player mode board button is clicked
int check_winner2P();                                                     // Check for a winner in two player mode
int check_tie2P();                                                        // Check for a tie in two player mode
int check_winner1P();                                                     // Minimax uses this function to check for winner
int check_tie1P();                                                        // Minimax uses this function to check for tie
void reset_game();                                                        // When restart game button is clicked
void two_player_mode();                                                   // When two player button is clicked
void one_player_mode();                                                   // Create the one player window
void diffsel();                                                           // Create the difficulty select menu
void one_player_button(GtkWidget *widget, gpointer data);                 // Button for 'One PLayer'
void mainmenu2P_button(GtkWidget *widget, gpointer data);                 // Button for 'Main Menu'
void two_player_button(GtkWidget *widget, gpointer data);                 // Button for 'Two Player'
void easymode_button(GtkWidget *widget, gpointer data);                   // Button for 'Easy'
void hardmode_button(GtkWidget *widget, gpointer data);                   // Button for 'Hard'
void impossiblemode_button(GtkWidget *widget, gpointer data);             // Button for 'Impossible'
void mleasymode_button(GtkWidget *widget, gpointer data);                 // Button for 'ML Easy'
void mlhardmode_button(GtkWidget *widget, gpointer data);                 // Button for 'ML Hard'
void mainmenu1P_button(GtkWidget *widget, gpointer data);                 // Button for 'Main Menu' in 1P mode
void main_menu();                                                         // Create the Main menu window
void apply_css();                                                         // Apply CSS for styling
void dark_mode_button(GtkWidget *widget, gpointer data);                  // Button for 'Dark Mode'
void win_toggle(int start_effect);                                        // Toggle for win, when win will trigger win.css
static gboolean draw_grid(GtkWidget *widget, cairo_t *cr, gpointer data); // Draw grid lines
void AImove();                                                            // AI move
void randmove(int *row, int *col);
void init_scoreboard(GtkWidget *vbox);
void update_scoreboard(int winner);
void reset_scoreboard();
int minimax(int depth, int alpha, int beta, int max); // Minimax algorithm
int bestmove(int *bestrow, int *bestcol);             // Function to start the minimax and choose the best move

// Apply CSS for styling
void apply_css()
{
    GtkCssProvider *provider = gtk_css_provider_new(); // Create new CSS provider

    // Load the main CSS
    gtk_css_provider_load_from_path(provider, "tictaktoe.css", NULL);                                                                    // Load CSS from tictaktoe.css file
    gtk_style_context_add_provider_for_screen(gdk_screen_get_default(), GTK_STYLE_PROVIDER(provider), GTK_STYLE_PROVIDER_PRIORITY_USER); // Apply CSS provider to default screen based on user priority

    // Load dark mode CSS if dark mode is on
    if (is_dark_mode)
    {
        GtkCssProvider *darkMode_provider = gtk_css_provider_new();                                                                                   // Create new CSS provider
        gtk_css_provider_load_from_path(darkMode_provider, "darkmode.css", NULL);                                                                     // Load CSS from darkmode.css file
        gtk_style_context_add_provider_for_screen(gdk_screen_get_default(), GTK_STYLE_PROVIDER(darkMode_provider), GTK_STYLE_PROVIDER_PRIORITY_USER); // Apply CSS dark mode provider to default screen based on user priority

        g_object_unref(darkMode_provider); // Release dark mode provider
    }

    // Load win CSS if win
    if (win == 1)
    {
        GtkCssProvider *win_provider = gtk_css_provider_new();                                                                                   // Create new CSS provider
        gtk_css_provider_load_from_path(win_provider, "win.css", NULL);                                                                          // Load CSS from win.css file
        gtk_style_context_add_provider_for_screen(gdk_screen_get_default(), GTK_STYLE_PROVIDER(win_provider), GTK_STYLE_PROVIDER_PRIORITY_USER); // Apply CSS win provider to default screen based on user priority

        g_object_unref(win_provider); // Release dark mode provider
    }

    g_object_unref(provider); // Release the main CSS provider
}

// Main function
int main(int argc, char *argv[])
{
    gtk_init(&argc, &argv); // Initialize GTK library
    init_audio();           // Starts Music engine
    main_menu();            // Calls for main menu function to display main menu window
    gtk_main();             // Start the GTK main loop
    cleanup_audio();        // Shut downs music when exiting the programe
    return 0;               // Exit the program
}

// Main Menu window
void main_menu()
{
    // Set up the main menu window
    mainMenu = gtk_window_new(GTK_WINDOW_TOPLEVEL);              // Create a new window for the main menu
    gtk_window_set_title(GTK_WINDOW(mainMenu), "Tic Tac Toe");   // Set the title of the window as Tic Tac Toe
    gtk_window_set_default_size(GTK_WINDOW(mainMenu), 600, 800); // Set the window size as width: 600, height: 800
    gtk_window_set_resizable(GTK_WINDOW(mainMenu), FALSE);       // Disable window resizing
    gtk_widget_set_name(mainMenu, "mainWindow");                 // Set mainMenu as id "mainWindow" for CSS styling

    // Create header label
    GtkWidget *headerLabel = gtk_label_new("TIC TAC TOE"); // Create a label with "TIC TAC TOE"
    gtk_widget_set_name(headerLabel, "header");            // Set headerLabel as id "header" for CSS styling

    // Create buttons for player modes
    GtkWidget *onePlayerButton = gtk_button_new_with_label("One Player"); // Create a one player mode button with label "One Player"
    gtk_widget_set_name(onePlayerButton, "onePlayerButton");              // Set onePlayerButton as id "onePlayerButton" for CSS styling
    GtkWidget *twoPlayerButton = gtk_button_new_with_label("Two Player"); // Create a two player mode button with label "Two Player"
    gtk_widget_set_name(twoPlayerButton, "twoPlayerButton");              // Set twoPlayerButton as id "twoPlayerButton" for CSS styling

    // Create toggle button for dark mode
    GtkWidget *darkModeButton = gtk_button_new();
    GtkWidget *moonicon = gtk_image_new_from_icon_name("weather-clear-night", GTK_ICON_SIZE_BUTTON); // Create icon image for dark mode button
    gtk_button_set_image(GTK_BUTTON(darkModeButton), moonicon);                                      // Set the icon image for the button
    gtk_widget_set_name(darkModeButton, "darkModeButton");                                           // Set darkModeButton as id "darkModeButton" for CSS styling

    // Create sound button with icon
    GtkWidget *soundButton = gtk_button_new();
    GtkWidget *soundIcon = gtk_image_new_from_icon_name("audio-volume-high", GTK_ICON_SIZE_BUTTON); // Create icon image for sound button
    gtk_button_set_image(GTK_BUTTON(soundButton), soundIcon);                                       // Set the icon image for the button
    gtk_widget_set_name(soundButton, "soundButton");                                                // Set soundButton as id "soundButton" for CSS styling

    g_signal_connect(onePlayerButton, "clicked", G_CALLBACK(one_player_button), NULL); // Calls for one_player_button function when onePlayerButton is clicked
    g_signal_connect(twoPlayerButton, "clicked", G_CALLBACK(two_player_button), NULL); // Calls for two_player_button function when twoPlayerButton is clicked
    g_signal_connect(darkModeButton, "clicked", G_CALLBACK(dark_mode_button), NULL);   // Calls for dark_mode_button function when darkModeButton is clicked
    g_signal_connect(soundButton, "clicked", G_CALLBACK(mute_music), NULL);            // Calls for mute_music function when darkModeButton is clicked

    // Create a GtkGrid for layout
    GtkWidget *grid = gtk_grid_new();
    gtk_widget_set_halign(grid, GTK_ALIGN_CENTER); // Center grid horizontally in the window
    gtk_widget_set_valign(grid, GTK_ALIGN_CENTER); // Center  grid vertically in the window

    // Set row and column spacing
    gtk_grid_set_row_spacing(GTK_GRID(grid), 20);    // Add 20 pixels of space between rows
    gtk_grid_set_column_spacing(GTK_GRID(grid), 20); // Add 20 pixels of space between columns

    // Add buttons to the grid
    // Place dark mode and sound buttons on the top-right corner of the grid (total size of each item 1 column, 1 row)
    gtk_grid_attach(GTK_GRID(grid), soundButton, 1, 0, 1, 1);    // Column 1, row 0
    gtk_grid_attach(GTK_GRID(grid), darkModeButton, 2, 0, 1, 1); // Column 2, row 0

    // Place header label and one & two player buttons in the center (total size of each item 3 columns, 1 row)
    gtk_grid_attach(GTK_GRID(grid), headerLabel, 0, 1, 3, 1);     // Column 0, row 1
    gtk_grid_attach(GTK_GRID(grid), onePlayerButton, 0, 2, 3, 1); // Column 0, row 2
    gtk_grid_attach(GTK_GRID(grid), twoPlayerButton, 0, 3, 3, 1); // Column 0, row 3

    // Add grid to the main window
    gtk_container_add(GTK_CONTAINER(mainMenu), grid);

    // Play Background music
    play_music(&main_menu_music);

    // Reset score board whenever you go back to main menu
    reset_scoreboard();

    // Reset the AI state back to default
    MLAIActive = 0;

    // Exit program when window closed
    g_signal_connect(mainMenu, "destroy", G_CALLBACK(gtk_main_quit), NULL);

    // Display the main menu window with all widgets
    gtk_widget_show_all(mainMenu);

    // Apply CSS styles
    apply_css();
}

// Two Player Mode game window
void two_player_mode()
{
    // Plays battle music
    play_music(&easy_music);

    // Set up the two player game window
    gameWindow = gtk_window_new(GTK_WINDOW_TOPLEVEL);              // Create a new window for the two player mode game
    gtk_window_set_title(GTK_WINDOW(gameWindow), "Tic Tac Toe");   // Set the title of the window as Tic Tac Toe
    gtk_window_set_default_size(GTK_WINDOW(gameWindow), 600, 800); // Set the window size as width: 600, height: 800
    gtk_window_set_resizable(GTK_WINDOW(gameWindow), FALSE);       // Disable window resizing
    gtk_widget_set_name(gameWindow, "playWindow");                 // Set gameWindow as id "playWindow" for CSS styling

    // Create a vertical box to hold the widgets
    GtkWidget *vbox = gtk_box_new(GTK_ORIENTATION_VERTICAL, 20);

    // Create header label and player's turn label
    GtkWidget *headerLabel = gtk_label_new("TIC TAC TOE"); // Create a label with the text "TIC TAC TOE"
    gtk_widget_set_name(headerLabel, "header");            // Set headerLabel as id "header" for CSS styling

    label = gtk_label_new("Player 1 (X) Turn"); // Create a label with the text "Player 1 (X) Turn"
    gtk_widget_set_name(label, "turnText");     // Set label as id "turnText" for CSS styling

    gtk_box_pack_start(GTK_BOX(vbox), headerLabel, FALSE, FALSE, 0); // Add header label to the vertical box
    gtk_box_pack_start(GTK_BOX(vbox), label, FALSE, FALSE, 0);       // Add label to the vertical box

    // Initialize Scoreboard
    init_scoreboard(vbox);

    // Create the 3x3 game board
    GtkWidget *gridContainer = create_board2P();
    gtk_widget_set_name(gridContainer, "gridContainer"); // Set gridContainer as id "gridContainer" for CSS styling

    // Centeralised gameboard
    gtk_box_pack_start(GTK_BOX(vbox), gridContainer, TRUE, TRUE, 0);

    // Add restart and menu buttons
    GtkWidget *restartButton = gtk_button_new_with_label("Restart");          // Create a restart button with the label "Restart"
    gtk_widget_set_name(restartButton, "restartButton");                      // Set a name for CSS styling
    g_signal_connect(restartButton, "clicked", G_CALLBACK(reset_game), NULL); // Calls for reset_game function when restartButton is clicked

    GtkWidget *menuButton = gtk_button_new_with_label("Back to Menu");            // Create a menu button with the label "Back to Menu"
    gtk_widget_set_name(menuButton, "menuButton");                                // Set menu button as id "menuButton" for CSS styling
    g_signal_connect(menuButton, "clicked", G_CALLBACK(mainmenu2P_button), NULL); // Calls for mainmenu2P_button when menuButton is clicked

    // Add restart and menu buttons to the vertical box
    gtk_box_pack_start(GTK_BOX(vbox), restartButton, FALSE, FALSE, 0); // Add restart button to the vertical box
    gtk_box_pack_start(GTK_BOX(vbox), menuButton, FALSE, FALSE, 0);    // Add menu button to the vertical box
    gtk_container_add(GTK_CONTAINER(gameWindow), vbox);                // Add the vertical box to the game window

    // Centralised restart and menu buttons
    gtk_widget_set_halign(vbox, GTK_ALIGN_CENTER);
    gtk_widget_set_valign(vbox, GTK_ALIGN_CENTER);

    // Exit program when window closed
    g_signal_connect(gameWindow, "destroy", G_CALLBACK(gtk_main_quit), NULL);

    // Display the game window (two player mode) with all widgets
    gtk_widget_show_all(gameWindow);

    apply_css(); // Apply CSS styles
}

// Create 3x3 Tic Tac Toe Board for two player mode
GtkWidget *create_board2P()
{
    GtkWidget *gridContainer = gtk_grid_new();           // Create a new grid container for the Tic Tac Toe board
    gtk_widget_set_name(gridContainer, "gridContainer"); // Set gridContainer as id "gridContainer" for CSS styling

    // Create buttons for each cell in the grid
    for (int i = 0; i < SIZE; i++) // Loop through each row in the grid
    {
        for (int j = 0; j < SIZE; j++) // Loop through each column in the grid
        {
            buttons[i][j] = gtk_button_new_with_label("");                                                                 // Create board buttons with empty label
            g_signal_connect(buttons[i][j], "clicked", G_CALLBACK(board_button_clicked2P), GINT_TO_POINTER(i * SIZE + j)); // Calls for board_button_clicked function when a button is clicked
            gtk_grid_attach(GTK_GRID(gridContainer), buttons[i][j], j, i, 1, 1);                                           // Attach the buttons to the grid container
            gtk_widget_set_size_request(buttons[i][j], 100, 100);                                                          // Set board button size as width: 100, height: 100
        }
    }

    // Set the drawing area to draw grid lines
    grid = gtk_drawing_area_new();                                    // Create a new drawing area for the grid
    gtk_widget_set_size_request(grid, 300, 300);                      // Set size of the drawing area as width: 300, height: 300
    gtk_grid_attach(GTK_GRID(gridContainer), grid, 0, 0, SIZE, SIZE); // Attach the drawing area to the grid container
    gtk_widget_set_name(grid, "grid");                                // Set grid as id "grid" for CSS styling
    g_signal_connect(grid, "draw", G_CALLBACK(draw_grid), NULL);      // Calls for draw_grid function to draw grid lines

    // centralised tic tac toe board
    gtk_widget_set_halign(gridContainer, GTK_ALIGN_CENTER); // Center the grid horizontally
    gtk_widget_set_valign(gridContainer, GTK_ALIGN_CENTER); // Center the grid vertically

    // Return the grid container
    return gridContainer;
}

// Draw grid lines for Tic Tac Toe board
static gboolean draw_grid(GtkWidget *widget, cairo_t *cr, gpointer data)
{
    // Set the color and width for the grid lines
    cairo_set_source_rgb(cr, 0, 0, 0); // Set the color of the grid lines as black
    cairo_set_line_width(cr, 2);       // Set the width of the grid lines as 2

    // Set vertical lines for the grid
    for (int i = 1; i < SIZE; i++) // Loop through each column in the grid
    {
        cairo_move_to(cr, 100 * i, 0);   // Move the cursor starting point of the line
        cairo_line_to(cr, 100 * i, 300); // Move the cursor ending point of the line
    }

    // Set horizontal lines for the grid
    for (int i = 1; i < SIZE; i++) // Loop through each row in the grid
    {
        cairo_move_to(cr, 0, 100 * i);   // Move the cursor starting point of the line
        cairo_line_to(cr, 300, 100 * i); // Move the cursor ending point of the line
    }

    cairo_stroke(cr); // Draw the grid lines based on the starting and ending points marked
    return FALSE;     // Return false to stop the drawing process
}

// Initialize game
void init_game()
{
    currentPlayer = 1;             // Player 1 starts
    game_active = 1;               // Game is active
    for (int i = 0; i < SIZE; i++) // Loop through each row in the grid
    {
        for (int j = 0; j < SIZE; j++) // Loop through each column in the grid
        {
            board[i][j] = 0;                                     // Set the board state as empty
            gtk_button_set_label(GTK_BUTTON(buttons[i][j]), ""); // Set board button label as empty
        }
    }
    gtk_label_set_text(GTK_LABEL(label), "Player 1 (X) Turn"); // Set the label text as "Player 1 (X) Turn"
    apply_css();                                               // Apply CSS
}

// Board button is clicked for two player mode
void board_button_clicked2P(GtkWidget *xoButton, gpointer data)
{
    gtk_widget_set_name(xoButton, "xoButton"); // Set the symbol button as id "xoButton" for CSS styling
    if (!game_active)
        return; // Ignore clicks if game is over

    int index = GPOINTER_TO_INT(data); // Get the index of the button clicked
    int row = index / SIZE;            // Calculate row number
    int col = index % SIZE;            // Calculate column number

    if (board[row][col] == 0)
    {                                    // Check if the cell is empty
        play_sound_effect(&click_music); // Sound effect when a box is ticked
        board[row][col] = currentPlayer; // mark the board

        // Mark the board button with X or O based on the current player
        gtk_button_set_label(GTK_BUTTON(buttons[row][col]), (currentPlayer == 1) ? "X" : "O");

        gtk_widget_set_name(buttons[row][col], "xoButton"); // Use button id "xoButton" for CSS styling

        check_winner2P(); // Check for a winner
        check_tie2P();    // Check for a tie

        if (game_active)
        { // Only switch turn if game is still active (game state: 0 for inactive, 1 for active)
            currentPlayer = (currentPlayer == 1) ? 2 : 1;
            gtk_label_set_text(GTK_LABEL(label), (currentPlayer == 1) ? "Player 1 (X) Turn" : "Player 2 (O) Turn"); // Update turn label to show the current's player turn
        }
    }
}

// Check for a winner for two player mode
int check_winner2P()
{
    // Check rows and columns
    for (int i = 0; i < SIZE; i++) // Loop 3 times to check each row & column (0, 1, 2)
    {
        // Check row's cells
        if (board[i][0] == board[i][1] && board[i][1] == board[i][2] && board[i][0] != 0) // Check if three cells in the row have the same symbol (X/O) marked & is not empty
        {
            game_active = 0;                                                                                        // Stop the game (Game state inactive)
            gtk_label_set_text(GTK_LABEL(label), (board[i][0] == 1) ? "Player 1 (X) Wins!" : "Player 2 (O) Wins!"); // Anounce winner based on the player's mark (X or O)
            update_scoreboard((board[i][0] == 1) ? 1 : 2);                                                          // Update scoreboard for winner

            // Return the score based on the player's mark (X or O)
            if (board[i][0] == 1)
            {
                return -10; // Return -10 if player 1 wins
            }
            else
            {
                return 10; // Return 10 if player 2 wins
            }
        }
        // Check column's cells
        if (board[0][i] == board[1][i] && board[1][i] == board[2][i] && board[0][i] != 0) // Check if three cells in the column have the same symbol (X/O) marked & is not empty
        {
            game_active = 0;                                                                                        // Stop the game (Game state inactive)
            gtk_label_set_text(GTK_LABEL(label), (board[0][i] == 1) ? "Player 1 (X) Wins!" : "Player 2 (O) Wins!"); // Announce winner based on the player's mark (X or O)
            update_scoreboard((board[0][i] == 1) ? 1 : 2);                                                          // Update scoreboard for winner

            // Return the score based on the player's mark (X or O)
            if (board[i][0] == 1)
            {
                return -10; // Return -10 if player 1 wins
            }
            else
            {
                return 10; // Return 10 if player 2 wins
            }
        }
    }

    // Check first diagonal's cell (top-left to bottom-right)
    if (board[0][0] == board[1][1] && board[1][1] == board[2][2] && board[0][0] != 0) // // Check if three cells in the diagonal have the same symbol marked and not empty
    {
        game_active = 0;                                                                                        // Stop the game
        gtk_label_set_text(GTK_LABEL(label), (board[0][0] == 1) ? "Player 1 (X) Wins!" : "Player 2 (O) Wins!"); // Anounce winner based on the player's mark (X or O)
        update_scoreboard((board[0][0] == 1) ? 1 : 2);                                                          // Update scoreboard for winner

        // Return the score based on the player's mark (X or O)
        if (board[0][0] == 1)
        {
            return -10; // Return -10 if player 1 wins
        }
        else
        {
            return 10; // Return 10 if player 2 wins
        }
    }
    // Check second diagonal's cell (top-right to bottom-left)
    if (board[0][2] == board[1][1] && board[1][1] == board[2][0] && board[0][2] != 0)
    {
        game_active = 0;                                                                                        // Stop the game
        gtk_label_set_text(GTK_LABEL(label), (board[0][2] == 1) ? "Player 1 (X) Wins!" : "Player 2 (O) Wins!"); // Anounce winner based on the player's mark (X or O)
        update_scoreboard((board[0][2] == 1) ? 1 : 2);                                                          // Update scoreboard for winner

        // Return the score based on the player's mark (X or O)
        if (board[0][2] == 1)
        {
            return -10; // Return -10 if player 1 wins
        }
        else
        {
            return 10; // Return 10 if player 2 wins
        }
    }

    return 0; // Return 0 if no winner
}

// Check for a tie for two player mode
int check_tie2P()
{
    int space = 9; // Total number of cells in the grid

    // Exit if game is inactive (game state: 0 for inative, 1 for active)
    if (!game_active)
        return space; // Return the total number of cells in the grid

    // Checks for non empty cell
    for (int i = 0; i < SIZE; i++) // Loop through each row in the grid
    {                              // Loop through each column in the grid
        for (int j = 0; j < SIZE; j++)
        {
            if (board[i][j] != 0) // Check if cell is marked
            {
                space -= 1; // Reduce number of empty cells available
            }
        }
    }
    // If all cells are filled and no winner
    if (space == 0)
    {
        game_active = 0;                                     // Stop the game (game state inactive)
        gtk_label_set_text(GTK_LABEL(label), "It's a Tie!"); // Announce tie
        update_scoreboard(3);                                // Update scoreboard for tie
    }
    return space; // Return the number of empty cells
}

// Initialize Scoreboard
void init_scoreboard(GtkWidget *vbox)
{
    // Scoreboard text
    char scoreText[1000] = {0};
    g_snprintf(scoreText, sizeof(scoreText), "Player 1    Tie     Player 2\n      %d           %d            %d", score[0], score[2], score[1]);
    scoreboard = gtk_label_new(scoreText);
    gtk_widget_set_name(scoreboard, "scoreText");

    gtk_box_pack_start(GTK_BOX(vbox), scoreboard, FALSE, FALSE, 10);
}

// Update Scoreboard
void update_scoreboard(int winner)
{
    // Update the respective score value depending on who won
    switch (winner)
    {
    case 1:                         // If Player 1 wins
        play_music(&you_win_music); // Play results sound effect
        win_toggle(1);              // Toggle win to produce win effect
        score[0] += 1;
        break;
    case 2: // If Player 2 wins
        if (choice >= 1 || MLAIActive == 1)
        {
            play_music(&you_lose_music); // Play results sound effect
            win_toggle(1);               // Toggle win to produce win effect
        }

        else
            play_music(&you_win_music); // Play results sound effect
        win_toggle(1);                  // Toggle win to produce win effect
        score[1] += 1;
        break;
    case 3:                      // If Tie
        play_music(&draw_music); // Play results sound effect
        win_toggle(1);           // Toggle win to produce win effect
        score[2] += 1;
        break;
    default:
        printf("Something wrong with winner value if i appeared in the terminal! :D %d", winner);
        break;
    }

    // Update Scoreboard Text with the new values
    char scoreText[1000] = {0};
    g_snprintf(scoreText, sizeof(scoreText), "Player 1    Tie     Player 2\n      %d           %d            %d", score[0], score[2], score[1]);
    gtk_label_set_text(GTK_LABEL(scoreboard), scoreText);
}

// Reset the scoreboard value to the default value
void reset_scoreboard()
{
    win_toggle(0);                   // Toggle win to off win effect
    memset(score, 0, sizeof(score)); // Reset the score values to 0
}

// Reset the game
void reset_game()
{
    if (choice == 1)
    {
        play_music(&easy_music);
        win_toggle(0); // Toggle win to off win effect
    }

    else if (choice == 3)
    {
        play_music(&hard_music);
        win_toggle(0); // Toggle win to off win effect
    }

    else if (choice == 4)
    {
        play_music(&impossible_music);
        win_toggle(0); // Toggle win to off win effect
    }

    else
        play_music(&easy_music);
    win_toggle(0); // Toggle win to off win effect
    play_sound_effect(&button_music);
    init_game();                 // Initialize the game
    gtk_widget_queue_draw(grid); // Refresh drawing area
}

// Switch to two player mode window
void two_player_button(GtkWidget *widget, gpointer data)
{
    play_sound_effect(&button_music); // Sound effect when a button is pressed
    gtk_widget_hide(mainMenu);        // Hide the main menu window
    two_player_mode();                // Switch to two player mode window
    init_game();                      // Initialize the game
}

// Switch to one player mode window
void one_player_button(GtkWidget *widget, gpointer data)
{
    play_sound_effect(&button_music); // Sound effect when a button is pressed
    gtk_widget_hide(mainMenu);        // Hide the main menu window
    diffsel();                        // Switch to difficulty select window
}

// Switch back to the main menu window from one player mode
void mainmenu2P_button(GtkWidget *widget, gpointer data)
{
    choice = 0;
    play_sound_effect(&button_music); // Sound effect when a button is pressed
    gtk_widget_hide(gameWindow);
    main_menu();
}

// Dark mode
void dark_mode_button(GtkWidget *widget, gpointer data)
{
    play_sound_effect(&button_music); // Sound effect when a button is pressed
    is_dark_mode = !is_dark_mode;     // Toggle dark mode state
    apply_css();                      // Reapply CSS based on new state
}

// Win mode
void win_toggle(int start_effect)
{
    if (start_effect == 1)
    {
        win = 1; // Set win mode to on
    }
    else if (start_effect == 0)
    {
        win = 0; // Set win mode to off
    }

    apply_css(); // Reapply CSS based on new state
}

int bestmove(int *bestrow, int *bestcol)
{
    int movescore;         // declare variables
    int bestscore = -1000; // sets the bestmove to a very low score
    int alpha = -1000;     // sets alpha to a low score
    int beta = 1000;       // sets beta to a low score

    for (int i = 0; i < 3; i++) // lopp through the rows
    {
        for (int j = 0; j < 3; j++) // loop through columns
        {
            if (board[i][j] == 0) // Check if cell is empty
            {
                board[i][j] = 2; // AI makes a move

                movescore = minimax(0, alpha, beta, 0); // recalls itself to simulate the game until terminal state is reached and score of the move is returned
                board[i][j] = 0;                        // Undo the move

                if (movescore > bestscore) // if the movescore if > bestscore
                {
                    bestscore = movescore; // bestscore will be updated
                    *bestrow = i;          // updates the index for the best move
                    *bestcol = j;          // updates the index for the best move
                }
                if (bestscore > alpha)
                {
                    alpha = bestscore; // updates alpha if the bestscore if more than alpha
                }

                if (beta <= alpha) // if beta is less than or equal to alpha, pruning occurs
                {
                    break;
                }
            }
        }
        if (beta <= alpha)
        {
            break; // Break out of the outer loop for pruning
        }
    }
    return bestscore; // bestscore is returned for the function to keep track
}

int minimax(int depth, int alpha, int beta, int max)
{
    int score = check_winner1P(); // initialises variable to the value that check_winner1P returns for ease of reading
    if (score == 10)              // if AI wins
    {
        return score - depth; // depth is subtracted from score to make AI choose the fasteset route to win
    }
    else if (score == -10) // if AI lose
    {
        return score + depth; // depth is added to score to make AI delay the loss
    }
    else if (check_tie1P() == 0)
    {
        return 0; // if draw, end the minimax and return score of 0
    }

    if (max == 1) // AI's turn (maximising player)
    {
        int bestscore = -1000;      // set best score to a low number
        for (int i = 0; i < 3; i++) // loop through rows
        {
            for (int j = 0; j < 3; j++) // loop through columns
            {
                if (board[i][j] == 0) // if space is empty
                {
                    board[i][j] = 2;                                    // AI makes a move
                    int movescore = minimax(depth + 1, alpha, beta, 0); // recalls itself to simulate the game until terminal state is reached and score of the move is returned
                    board[i][j] = 0;                                    // undo the move
                    if (movescore > bestscore)
                    {
                        bestscore = movescore; // updates bestscore if movescore is higher
                    }
                    if (bestscore > alpha)
                    {
                        alpha = bestscore; // updates alpha if bestscore is higher
                    }
                    if (beta <= alpha) // if beta is less than or equals to alpha, pruning occurs
                    {
                        break;
                    }
                }
            }
            if (beta <= alpha)
            {
                break; // breaks out of the outer loop for pruning
            }
        }
        return bestscore; // bestscore is returned for minimax to keep track
    }

    if (max == 0) // Player's turn (minimising player)
    {
        int bestscore = 1000;       // sets bestscore to a high value
        for (int i = 0; i < 3; i++) // loop through rows
        {
            for (int j = 0; j < 3; j++) // loop through columns
            {
                if (board[i][j] == 0) // if board space is empty
                {
                    board[i][j] = 1;                                    // Player makes a move
                    int movescore = minimax(depth + 1, alpha, beta, 1); // recalls itself to simulate the game until terminal state is reached and score of the move is returned
                    board[i][j] = 0;                                    // undo the move
                    if (movescore < bestscore)
                    {
                        bestscore = movescore; // updates bestscore if movescore is lower
                    }
                    if (bestscore < beta)
                    {
                        beta = bestscore; // updates beta if bestscore is lower
                    }
                    if (alpha >= beta) // if alpha is more than or equals to beta, pruning occurs
                    {
                        break;
                    }
                }
            }
            if (alpha >= beta)
            {
                break; // breaks out of the outer loop for pruning
            }
        }
        return bestscore; // bestscore is returned for fucntion to keep track
    }
}

void one_player_mode()
{
    // Set up the one player game window
    gameWindow = gtk_window_new(GTK_WINDOW_TOPLEVEL);              // Create a new window for the two player mode game
    gtk_window_set_title(GTK_WINDOW(gameWindow), "Tic Tac Toe");   // Set the title of the window as Tic Tac Toe
    gtk_window_set_default_size(GTK_WINDOW(gameWindow), 600, 800); // Set the window size as width: 600, height: 800
    gtk_window_set_resizable(GTK_WINDOW(gameWindow), FALSE);       // Disable window resizing
    gtk_widget_set_name(gameWindow, "playWindow");                 // Set gameWindow as id "playWindow" for CSS styling

    // Create a vertical box to hold the widgets
    GtkWidget *vbox = gtk_box_new(GTK_ORIENTATION_VERTICAL, 20);

    // Create header label and player's turn label
    GtkWidget *headerLabel = gtk_label_new("1P Mode"); // Create a label with the text "1P Mode"
    gtk_widget_set_name(headerLabel, "header");        // Set headerLabel as id "header" for CSS styling
    label = gtk_label_new("How good are you?");        // Create a label with the text "Player 1 (X) Turn"
    gtk_widget_set_name(label, "turnText");            // Set label as id "turnText" for CSS styling

    gtk_box_pack_start(GTK_BOX(vbox), headerLabel, FALSE, FALSE, 0); // Add header label to the vertical box
    gtk_box_pack_start(GTK_BOX(vbox), label, FALSE, FALSE, 0);       // Add label to the vertical box

    // Initialize Scoreboard
    init_scoreboard(vbox);

    // Create the 3x3 game board
    GtkWidget *gridContainer = create_board1P();
    gtk_widget_set_name(gridContainer, "gridContainer"); // Set gridContainer as id "gridContainer" for CSS styling

    // Centeralised gameboard
    gtk_box_pack_start(GTK_BOX(vbox), gridContainer, TRUE, TRUE, 0);

    // Add restart and menu buttons
    GtkWidget *restartButton = gtk_button_new_with_label("Restart");          // Create a restart button with the label "Restart"
    gtk_widget_set_name(restartButton, "restartButton");                      // Set a name for CSS styling
    g_signal_connect(restartButton, "clicked", G_CALLBACK(reset_game), NULL); // Calls for reset_game function when restartButton is clicked

    GtkWidget *mainmenu1P = gtk_button_new_with_label("Back to Menu");            // Create a mainmenu1P button with the label "Back to Menu"
    gtk_widget_set_name(mainmenu1P, "menuButton");                                // Set mainmenu1P button as id "menuButton" for CSS styling
    g_signal_connect(mainmenu1P, "clicked", G_CALLBACK(mainmenu2P_button), NULL); // Calls for mainmenu2P_button when mainmenu1P is clicked

    gtk_box_pack_start(GTK_BOX(vbox), restartButton, FALSE, FALSE, 0); // Add restart button to the vertical box
    gtk_box_pack_start(GTK_BOX(vbox), mainmenu1P, FALSE, FALSE, 0);    // Add menu button to the vertical box
    gtk_container_add(GTK_CONTAINER(gameWindow), vbox);                // Add the vertical box to the game window

    // centralised restart and menu buttons
    gtk_widget_set_halign(vbox, GTK_ALIGN_CENTER);
    gtk_widget_set_valign(vbox, GTK_ALIGN_CENTER);

    // Exit program when window closed
    g_signal_connect(gameWindow, "destroy", G_CALLBACK(gtk_main_quit), NULL);

    gtk_widget_show_all(gameWindow);
    apply_css(); // Apply CSS styles
    init_game(); // Initialise game
}

// Create 3x3 Tic Tac Toe Board
GtkWidget *create_board1P()
{
    GtkWidget *gridContainer = gtk_grid_new();           // Create a new grid container for the Tic Tac Toe board
    gtk_widget_set_name(gridContainer, "gridContainer"); // Set gridContainer as id "gridContainer" for CSS styling

    // Create buttons for each cell in the grid
    for (int i = 0; i < SIZE; i++) // Loop through each row in the grid
    {
        for (int j = 0; j < SIZE; j++) // Loop through each column in the grid
        {
            buttons[i][j] = gtk_button_new_with_label("");                                                                 // Create board buttons with empty label
            g_signal_connect(buttons[i][j], "clicked", G_CALLBACK(board_button_clicked1P), GINT_TO_POINTER(i * SIZE + j)); // Calls for board_button_clicked function when a button is clicked
            gtk_grid_attach(GTK_GRID(gridContainer), buttons[i][j], j, i, 1, 1);                                           // Attach the buttons to the grid container
            gtk_widget_set_size_request(buttons[i][j], 100, 100);                                                          // Set board button size as width: 100, height: 100
        }
    }

    // Set the drawing area to draw grid lines
    grid = gtk_drawing_area_new();                                    // Create a new drawing area for the grid
    gtk_widget_set_size_request(grid, 300, 300);                      // Set size of the drawing area as width: 300, height: 300
    gtk_grid_attach(GTK_GRID(gridContainer), grid, 0, 0, SIZE, SIZE); // Attach the drawing area to the grid container
    gtk_widget_set_name(grid, "grid");                                // Set grid as id "grid" for CSS styling
    g_signal_connect(grid, "draw", G_CALLBACK(draw_grid), NULL);      // Calls for draw_grid function to draw grid lines

    // centralised tic tac toe board
    gtk_widget_set_halign(gridContainer, GTK_ALIGN_CENTER); // Center the grid horizontally
    gtk_widget_set_valign(gridContainer, GTK_ALIGN_CENTER); // Center the grid vertically

    // Return the grid container
    return gridContainer;
}

// Button of the grid is clicked
void board_button_clicked1P(GtkWidget *xoButton, gpointer data)
{
    gtk_widget_set_name(xoButton, "xoButton"); // Set a name for CSS styling
    if (!game_active)
        return; // Ignore clicks if game is over

    int index = GPOINTER_TO_INT(data);
    int row = index / SIZE; // Calculate row number
    int col = index % SIZE; // Calculate column number

    if (board[row][col] == 0)
    {                                    // Check if the cell is empty
        play_sound_effect(&click_music); // click effect when a box is ticked
        board[row][col] = 1;             // mark the board

        // Set the button label directly
        gtk_button_set_label(GTK_BUTTON(buttons[row][col]), "X");

        // Set a name for the button for CSS styling
        gtk_widget_set_name(buttons[row][col], "xoButton"); // Use the button's name

        check_winner2P();
        check_tie2P();

        if (game_active)
        { // Only switch turn if game is still active

            if (MLAIActive == 1) // If enabled, use the ML AI instead of MinMax AI 
                MLAImove();
            else
                AImove(); // AI makes a move
        }
    }
}

// ML AI Logic
void MLAImove()
{
    // Get the AI move coordinates from ML header file function
    int moveCoord = GetMLAIMove(board);

    int rowPos = 0;
    int colPos = 0;

    // Convert the move coordinates from 1D coord to 2D coord. RowPos and ColPos to be updated with the 2D coordinates
    Convert1DBoardCoordTo2DCoord(moveCoord, &rowPos, &colPos);

    if (board[rowPos][colPos] == 0) // Check if the cell is empty
    {
        board[rowPos][colPos] = 2; // Update board with the AI selected move

        // Set the button label directly
        gtk_button_set_label(GTK_BUTTON(buttons[rowPos][colPos]), "O");

        // Set a name for the button for CSS styling
        gtk_widget_set_name(buttons[rowPos][colPos], "xoButton"); // Use the button's name

        check_winner2P(); // check if anyone has won
        check_tie2P();    // check for tie
    }
    else
        printf("Board Coord {%d,%d}", rowPos, colPos); // For Debugging Purpose
}

void AImove()
{
    int row, col, difficulty; // declaring variables

    switch (choice) // determines the difficulty depending on the value of 'choice'
    {
    case 1:
        difficulty = 30; // 70% chance for AI to make a random move
        break;

    case 3:
        difficulty = 80; // 20% chance for AI to make a random move
        break;

    case 4:
        difficulty = 102; // 0% chance for AI to make a random move
        break;
    }
    srand(time(NULL));         // set seed of random number generator to be based on current time to ensure that the numbers generated does not have a pattern
    int random = rand() % 101; // choose a number from 0-100
    if (difficulty <= random)
    {
        randmove(&row, &col); // if random number is higher than or equals to 'difficulty', AI makes a random move
    }
    else
    {
        bestmove(&row, &col); // else the bestmove is played
    }
    if (board[row][col] == 0) // Check if the cell is empty
    {
        board[row][col] = 2; // AI takes its turn

        // Set the button label directly
        gtk_button_set_label(GTK_BUTTON(buttons[row][col]), "O");

        // Set a name for the button for CSS styling
        gtk_widget_set_name(buttons[row][col], "xoButton"); // Use the button's name

        check_winner2P(); // check if anyone has won
        check_tie2P();    // check for tie
    }
}

// Check for a winner for one player mode
int check_winner1P()
{
    int status = 0;
    for (int i = 0; i < 3; i++)
    {
        if (board[i][0] != 0 && board[i][1] != 0 && board[i][2] != 0)
        {
            if (board[i][0] == 1 && board[i][1] == 1 && board[i][2] == 1) // check row //
            {
                status = -10;
            }
            else if (board[i][0] == 2 && board[i][1] == 2 && board[i][2] == 2)
            {
                status = 10;
            }
        }
        if (board[0][i] != 0 && board[1][i] != 0 && board[2][i] != 0)
        {
            if (board[0][i] == 1 && board[1][i] == 1 && board[2][i] == 1) // check column //
            {
                status = -10;
            }
            else if (board[0][i] == 2 && board[1][i] == 2 && board[2][i] == 2)
            {
                status = 10;
            }
        }
    }

    if (board[0][0] != 0 && board[1][1] != 0 && board[2][2] != 0)
    {
        if (board[0][0] == 1 && board[1][1] == 1 && board[2][2] == 1) // check diagonal //
        {
            status = -10;
        }
        else if (board[0][0] == 2 && board[1][1] == 2 && board[2][2] == 2)
        {
            status = 10;
        }
    }
    if (board[0][2] != 0 && board[1][1] != 0 && board[2][0] != 0)
    {
        if (board[0][2] == 1 && board[1][1] == 1 && board[2][0] == 1) // check diagonal //
        {
            status = -10;
        }
        else if (board[0][2] == 2 && board[1][1] == 2 && board[2][0] == 2)
        {
            status = 10;
        }
    }
    return status;
}

// check for tie
int check_tie1P()
{
    int space = 9;
    // Checks for non empty cell
    for (int i = 0; i < SIZE; i++)
    {
        for (int j = 0; j < SIZE; j++)
        {
            if (board[i][j] != 0)
            {
                space = space - 1;
            }
        }
    }
    return space;
}

void randmove(int *row, int *col)
{
    int randrow, randcol, availmoves_index, board_button_index, count;
    count = 0;
    for (int i = 0; i < SIZE; i++) // loops thtough each row
    {
        for (int j = 0; j < SIZE; j++) // loops thourgh each col
        {
            if (board[i][j] == 0) // if board is an empty space
            {
                availmoves[count] = i * SIZE + j; // convert index into flattened index and store in another aray
                count++;                          // count is incremented everytime an empty space is found
            }
        }
    }

    availmoves_index = rand() % count;                 // choose a random number within the range of empty spaces left
    board_button_index = availmoves[availmoves_index]; // retrives the flattened index from the array
    randrow = board_button_index / SIZE;               // flattened index is converted back to 2d index i and j
    randcol = board_button_index % SIZE;

    *row = randrow; // the index is then passed to pointer variables to return the values to be used in another function
    *col = randcol;
}

void diffsel()
{
    // window set-up
    diffMenu = gtk_window_new(GTK_WINDOW_TOPLEVEL);
    gtk_window_set_title(GTK_WINDOW(diffMenu), "Tic Tac Toe");
    gtk_window_set_default_size(GTK_WINDOW(diffMenu), 600, 800);
    gtk_window_set_resizable(GTK_WINDOW(diffMenu), FALSE);
    gtk_widget_set_name(diffMenu, "mainWindow");

    // Create header label
    GtkWidget *headerLabel = gtk_label_new("SELECT YOUR \n DIFFICULTY!!!");
    gtk_widget_set_name(headerLabel, "header");

    GtkWidget *vbox = gtk_box_new(GTK_ORIENTATION_VERTICAL, 20);

    // Exit program when window closed
    g_signal_connect(diffMenu, "destroy", G_CALLBACK(gtk_main_quit), NULL);

    apply_css(); // Apply CSS styles

    // Create buttons for difficulties
    GtkWidget *easy_button = gtk_button_new_with_label("EASY");
    gtk_widget_set_name(easy_button, "easy"); // Set a name for CSS styling
    GtkWidget *medium_button = gtk_button_new_with_label("NORMAL");
    gtk_widget_set_name(medium_button, "normal"); // Set a name for CSS styling
    GtkWidget *hard_button = gtk_button_new_with_label("HARD");
    gtk_widget_set_name(hard_button, "hard"); // Set a name for CSS styling
    GtkWidget *impossible_button = gtk_button_new_with_label("IMPOSSIBLE!!!");
    gtk_widget_set_name(impossible_button, "impossible"); // Set a name for CSS styling
    GtkWidget *mainmenu1P = gtk_button_new_with_label("Main Menu");
    gtk_widget_set_name(mainmenu1P, "mainmenu1P"); // Set a name for CSS styling

    // Create buttons for ML difficulties
    GtkWidget *mleasy_button = gtk_button_new_with_label("ML Easy");
    gtk_widget_set_name(mleasy_button, "mleasy");
    GtkWidget *mlhard_button = gtk_button_new_with_label("ML Hard");
    gtk_widget_set_name(mlhard_button, "mlhard");

    // Create a GtkGrid for layout
    GtkWidget *grid = gtk_grid_new();
    gtk_widget_set_halign(grid, GTK_ALIGN_CENTER); // Center the grid in the window
    gtk_widget_set_valign(grid, GTK_ALIGN_CENTER); // Center the grid vertically

    // Set row and column spacing
    gtk_grid_set_row_spacing(GTK_GRID(grid), 20);    // Add 20 pixels of space between rows
    gtk_grid_set_column_spacing(GTK_GRID(grid), 20); // Add 20 pixels of space between columns

    // Place the header label and other buttons in the center (starting from row 1)
    gtk_grid_attach(GTK_GRID(grid), headerLabel, 0, 0, 3, 1);
    gtk_grid_attach(GTK_GRID(grid), easy_button, 1, 1, 1, 1);
    gtk_grid_attach(GTK_GRID(grid), hard_button, 1, 2, 1, 1);
    gtk_grid_attach(GTK_GRID(grid), impossible_button, 1, 3, 1, 1);
    gtk_grid_attach(GTK_GRID(grid), mleasy_button, 1, 4, 1, 1);
    gtk_grid_attach(GTK_GRID(grid), mlhard_button, 1, 5, 1, 1);
    gtk_grid_attach(GTK_GRID(grid), mainmenu1P, 1, 6, 1, 1);

    g_signal_connect(mainmenu1P, "clicked", G_CALLBACK(mainmenu1P_button), NULL);
    g_signal_connect(easy_button, "clicked", G_CALLBACK(easymode_button), NULL);
    g_signal_connect(hard_button, "clicked", G_CALLBACK(hardmode_button), NULL);
    g_signal_connect(impossible_button, "clicked", G_CALLBACK(impossiblemode_button), NULL);
    g_signal_connect(mleasy_button, "clicked", G_CALLBACK(mleasymode_button), NULL);
    g_signal_connect(mlhard_button, "clicked", G_CALLBACK(mlhardmode_button), NULL);

    gtk_container_add(GTK_CONTAINER(diffMenu), grid);

    gtk_widget_show_all(diffMenu);
}

void easymode_button(GtkWidget *widget, gpointer data)
{
    play_music(&easy_music);
    play_sound_effect(&button_music); // Sound effect when a button is pressed
    choiceptr = &choice;
    *choiceptr = 1;
    gtk_widget_hide(diffMenu);
    one_player_mode();
}

void hardmode_button(GtkWidget *widget, gpointer data)
{
    play_music(&hard_music);
    play_sound_effect(&button_music); // Sound effect when a button is pressed
    choiceptr = &choice;
    *choiceptr = 3;
    gtk_widget_hide(diffMenu);
    one_player_mode();
}

void impossiblemode_button(GtkWidget *widget, gpointer data)
{
    play_music(&impossible_music);
    play_sound_effect(&button_music); // Sound effect when a button is pressed
    choiceptr = &choice;
    *choiceptr = 4;
    gtk_widget_hide(diffMenu);
    one_player_mode();
}

void mleasymode_button(GtkWidget *widget, gpointer data)
{
    play_music(&impossible_music);
    play_sound_effect(&button_music); // Sound effect when a button is pressed

    MLAIActive = 1; // Set AI to be on ML state rather than MinMax
    InitMLModelEasy(); // Call the model to set up using the untrained coefficient and intercept from the ml header file

    gtk_widget_hide(diffMenu);
    one_player_mode();
}

void mlhardmode_button(GtkWidget *widget, gpointer data)
{
    play_music(&impossible_music);
    play_sound_effect(&button_music); // Sound effect when a button is pressed

    MLAIActive = 1; // Set AI to be on ML state rather than MinMax
    InitMLModel(); // call the model to set up using the trained coefficient and intercept from the ml header file

    gtk_widget_hide(diffMenu);
    one_player_mode();
}

void mainmenu1P_button(GtkWidget *widget, gpointer data)
{
    choiceptr = &choice;
    choice = 0;
    play_sound_effect(&button_music); // Sound effect when a button is pressed
    gtk_widget_hide(diffMenu);
    gtk_widget_hide(gameWindow);
    main_menu();
}

// Initialize MiniAudio
void init_audio() 
{
    if (ma_engine_init(NULL, &engine) != MA_SUCCESS) 
    {
        g_printerr("Failed to initialize audio engine.\n");
    } 

    if (ma_sound_init_from_file(&engine, "music_files/MainMenu.mp3", MA_SOUND_FLAG_STREAM, NULL, NULL, &main_menu_music) != MA_SUCCESS) 
    {
        printf("Failed to load Main_Menu_Music.\n");
    }

    if (ma_sound_init_from_file(&engine, "music_files/Easy.mp3", MA_SOUND_FLAG_STREAM, NULL, NULL, &easy_music) != MA_SUCCESS)
    {
        printf("Failed to load easy_music.\n");
    }

    if (ma_sound_init_from_file(&engine, "music_files/Hard.mp3", MA_SOUND_FLAG_STREAM, NULL, NULL, &hard_music) != MA_SUCCESS) 
    {
        printf("Failed to load hard_music.\n");
    }

    if (ma_sound_init_from_file(&engine, "music_files/Impossible.mp3", MA_SOUND_FLAG_STREAM, NULL, NULL, &impossible_music) != MA_SUCCESS) 
    {
        printf("Failed to load impossible_music.\n");
    }

    if (ma_sound_init_from_file(&engine, "music_files/YouWin.mp3", MA_SOUND_FLAG_STREAM, NULL, NULL, &you_win_music) != MA_SUCCESS) 
    {
        printf("Failed to load you_win_music.\n");
    }

    if (ma_sound_init_from_file(&engine, "music_files/YouLose.mp3", MA_SOUND_FLAG_STREAM, NULL, NULL, &you_lose_music) != MA_SUCCESS)  
    {
        printf("Failed to load you_lose_music.\n");
    }
    
    if (ma_sound_init_from_file(&engine, "music_files/ButtonPress.mp3", MA_SOUND_FLAG_STREAM, NULL, NULL, &button_music) != MA_SUCCESS) 
    {
        printf("Failed to load button_music.\n");
    }

    if (ma_sound_init_from_file(&engine, "music_files/Click.mp3", MA_SOUND_FLAG_STREAM, NULL, NULL, &click_music) != MA_SUCCESS) 
    {
        printf("Failed to load click_music.\n");
    }

    if (ma_sound_init_from_file(&engine, "music_files/draw.mp3", MA_SOUND_FLAG_STREAM, NULL, NULL, &draw_music) != MA_SUCCESS) 
    {
        printf("Failed to load click_music.\n");
    }

    ma_sound_set_volume(&button_music, 1);            //Set button pressed sound effect volume to 100%
    ma_sound_set_volume(&click_music, 1.5);           //Set click effect volume to 150%
    ma_sound_set_volume(&easy_music, 0.4);            //Set easy mode volume to 40%
    ma_sound_set_volume(&hard_music, 0.4);            //Set hard mode volume to 40%
    ma_sound_set_volume(&impossible_music, 0.4);      //Set impossible volume to 40%      
    ma_sound_set_volume(&draw_music, 0.5);            //Set impossible volume to 50%
    ma_sound_set_volume(&main_menu_music, 0.4);       //Set main_menu music to 40%   
    ma_sound_set_volume(&you_win_music, 0.5);         //Set you win music to 50%   
    ma_sound_set_volume(&you_lose_music, 0.5);        ///Set you lose music to 50%     
}

// Shutdown MiniAudio engine
void cleanup_audio() 
{
    ma_sound_uninit(&main_menu_music);
    ma_sound_uninit(&easy_music);
    ma_sound_uninit(&hard_music);
    ma_sound_uninit(&impossible_music);
    ma_sound_uninit(&you_win_music);
    ma_sound_uninit(&you_lose_music);
    ma_sound_uninit(&button_music);
    ma_sound_uninit(&click_music);
    ma_sound_uninit(&draw_music);
    ma_engine_uninit(&engine);
}

//Plays BackGround music
void play_music(ma_sound *music)
{   
    if (is_muted ==0)                                   //If game is not muted
    {
        stop_all_music();
        ma_sound_seek_to_pcm_frame(music, 0);            //Restart music to 0:00
        ma_sound_set_looping(music, MA_TRUE);            //Loops the music
        ma_sound_start(music);                           //start background music        
    }
    else                                               //If game is muted
    {
        stop_all_music();
    }
}

//Plays sound effect music
void play_sound_effect(ma_sound *music)
{   
    ma_sound_seek_to_pcm_frame(music, 0);            //Restart sound effect music to 0:00
    ma_sound_start(music);                           //Start sound effect music
}

//Stops all music
void stop_all_music()
{
    ma_sound_stop(&main_menu_music);                //Stop main menu music
    ma_sound_stop(&easy_music);                     //Stop easy music
    ma_sound_stop(&hard_music);                     //Stop hard music
    ma_sound_stop(&impossible_music);               //Stop impossible music
    ma_sound_stop(&you_win_music);                  //Stop you win music
    ma_sound_stop(&you_lose_music);                 //Stop you lose music
    ma_sound_stop(&draw_music);                     //Stop you lose music    
}    

// Toggles muting of all music
void mute_music()
{
    int *is_muted_ptr = &is_muted;
    if (is_muted ==1) //if mute button is pressed when game is muted
    {
        // Unmute music
        *is_muted_ptr = 0;        
        play_music(&main_menu_music);
        printf("%d",is_muted);
    }
    else             //if mute button is pressed when game is not muted 
    {
        // Mute music
        stop_all_music();
        *is_muted_ptr = 1;
         printf("%d",is_muted);
    }
}

/************************************************************************/

