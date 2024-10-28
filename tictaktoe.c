#include <gtk/gtk.h> //GUI library to call out new window

#define SIZE 3 // Size of the Tic Tac Toe grid (3x3)

// Global Variables Declaration
GtkWidget *buttons[SIZE][SIZE];
GtkWidget *label;// Label to display the current player's turn
GtkWidget *mainMenu;
GtkWidget *gameWindow;
GtkWidget *grid; // Define the grid for the Tic Tac Toe buttons
GtkWidget *create_board();
int board[SIZE][SIZE];// 2D array store the state of the game (0 for empty, 1 for player 1, 2 for player 2)
int currentPlayer; // Track the current player (1 or 2)
int game_active; // Flag to indicate if the game is active (1) or over (0)

// Function Declaration
void init_game();
void on_button_clicked(GtkWidget *button, gpointer data);
void check_winner();
void check_tie();
void reset_game(); // when restart game button is clicked
void two_player_mode(); // when two player button is clicked
void main_menu_button(GtkWidget *widget, gpointer data);
void two_player_button();
void main_menu();
void apply_css();
static gboolean draw_grid(GtkWidget *widget, cairo_t *cr, gpointer data);


int main(int argc, char *argv[]) {
    gtk_init(&argc, &argv); // Initialize GTK library
    
    main_menu();
    
    gtk_main();
    return 0; // Exit the program
}

// Apply CSS for styling
void apply_css() {
    GtkCssProvider *provider = gtk_css_provider_new(); // Create a new CSS provider
    gtk_css_provider_load_from_data(provider, 
        "label { font-size: 18px; font-weight: bold; }" // Set the font size and weight for labels
        "button { font-size: 18px; padding: 10px;}" // Set the font size and padding for buttons
        "button:hover { background-color: gray; }"
        "#header { font-size: 40px; font-weight: bold; font-family: Arial; }" 
        , -1, NULL);
    
    gtk_style_context_add_provider_for_screen(gdk_screen_get_default(), GTK_STYLE_PROVIDER(provider), GTK_STYLE_PROVIDER_PRIORITY_USER);
    g_object_unref(provider); // Release the CSS provider
}

// Main Menu
void main_menu() {
    //window set-up
    mainMenu = gtk_window_new(GTK_WINDOW_TOPLEVEL);
    gtk_window_set_title(GTK_WINDOW(mainMenu), "Tic Tac Toe"); 
    gtk_window_set_default_size(GTK_WINDOW(mainMenu), 400, 500); 
    gtk_window_set_resizable(GTK_WINDOW(mainMenu), FALSE);

    // Create header label
    GtkWidget *headerLabel = gtk_label_new("TIC TAC TOE"); 
    gtk_widget_set_name(headerLabel, "header");
    
    GtkWidget *vbox = gtk_box_new(GTK_ORIENTATION_VERTICAL, 20);

    // Create buttons for player modes
    GtkWidget *onePlayerButton = gtk_button_new_with_label("One Player");
    GtkWidget *twoPlayerButton = gtk_button_new_with_label("Two Player");

    g_signal_connect(onePlayerButton, "clicked", G_CALLBACK(two_player_button), NULL); // code to switch to one player game
    g_signal_connect(twoPlayerButton, "clicked", G_CALLBACK(two_player_button), NULL);

    // Add buttons to the vertical box
    gtk_box_pack_start(GTK_BOX(vbox), headerLabel, FALSE, FALSE, 0); 
    gtk_box_pack_start(GTK_BOX(vbox), onePlayerButton, FALSE, FALSE, 0);
    gtk_box_pack_start(GTK_BOX(vbox), twoPlayerButton, FALSE, FALSE, 0);

    //Centralised buttons
    gtk_container_add(GTK_CONTAINER(mainMenu), vbox);
    gtk_widget_set_halign(vbox, GTK_ALIGN_CENTER); 
    gtk_widget_set_valign(vbox, GTK_ALIGN_CENTER); 

    //Exit program when window closed
    g_signal_connect(mainMenu, "destroy", G_CALLBACK(gtk_main_quit), NULL);
    
    gtk_widget_show_all(mainMenu);

    apply_css(); // Apply CSS styles
}

// Two Player Mode
void two_player_mode() {
    // Set up the two player game window
    gameWindow = gtk_window_new(GTK_WINDOW_TOPLEVEL);
    gtk_window_set_title(GTK_WINDOW(gameWindow), "Tic Tac Toe");
    gtk_window_set_default_size(GTK_WINDOW(gameWindow), 400, 500); 
    gtk_window_set_resizable(GTK_WINDOW(gameWindow), FALSE);
    
    GtkWidget *vbox = gtk_box_new(GTK_ORIENTATION_VERTICAL, 20);

    //Create header label and player's turn label
    GtkWidget *headerLabel = gtk_label_new("TIC TAC TOE"); 
    gtk_widget_set_name(headerLabel, "header"); 
    label = gtk_label_new("Player 1 (X) Turn");

    gtk_box_pack_start(GTK_BOX(vbox), headerLabel, FALSE, FALSE, 0);
    gtk_box_pack_start(GTK_BOX(vbox), label, FALSE, FALSE, 0);
    
    // Create the 3x3 game board
    GtkWidget *gridContainer = create_board();
    
    // Centeralised gameboard
    gtk_box_pack_start(GTK_BOX(vbox), gridContainer, TRUE, TRUE, 0); 
    
    // Add restart and menu buttons
    GtkWidget *restartButton = gtk_button_new_with_label("Restart");
    g_signal_connect(restartButton, "clicked", G_CALLBACK(reset_game), NULL);
    
    GtkWidget *menuButton = gtk_button_new_with_label("Back to Menu");
    g_signal_connect(menuButton, "clicked", G_CALLBACK(main_menu_button), NULL);
    
    gtk_box_pack_start(GTK_BOX(vbox), restartButton, FALSE, FALSE, 0);
    gtk_box_pack_start(GTK_BOX(vbox), menuButton, FALSE, FALSE, 0);

    gtk_container_add(GTK_CONTAINER(gameWindow), vbox);

    //centralised restart and menu buttons
    gtk_widget_set_halign(vbox, GTK_ALIGN_CENTER);
    gtk_widget_set_valign(vbox, GTK_ALIGN_CENTER);

    //Exit program when window closed
    g_signal_connect(gameWindow, "destroy", G_CALLBACK(gtk_main_quit), NULL);

    gtk_widget_show_all(gameWindow);
    apply_css(); // Apply CSS styles
}

// Create 3x3 Tic Tac Toe Board
GtkWidget* create_board() {
    GtkWidget *gridContainer = gtk_grid_new();

    // Create buttons for each cell in the grid
    for (int i = 0; i < SIZE; i++) {
        for (int j = 0; j < SIZE; j++) {
            buttons[i][j] = gtk_button_new_with_label(""); // Empty label initially
            g_signal_connect(buttons[i][j], "clicked", G_CALLBACK(on_button_clicked), GINT_TO_POINTER(i * SIZE + j));
            gtk_grid_attach(GTK_GRID(gridContainer), buttons[i][j], j, i, 1, 1);
            gtk_widget_set_size_request(buttons[i][j], 100, 100); // Set button size
        }
    }

    // Set the drawing area to draw grid lines
    grid = gtk_drawing_area_new();
    gtk_widget_set_size_request(grid, 300, 300); // Set size of the drawing area
    gtk_grid_attach(GTK_GRID(gridContainer), grid, 0, 0, SIZE, SIZE);
    g_signal_connect(grid, "draw", G_CALLBACK(draw_grid), NULL);

    //centralised tic tac toe board
    gtk_widget_set_halign(gridContainer, GTK_ALIGN_CENTER);
    gtk_widget_set_valign(gridContainer, GTK_ALIGN_CENTER);

    return gridContainer;
}

// Draw grid lines 
static gboolean draw_grid(GtkWidget *widget, cairo_t *cr, gpointer data) {
    // Set black color for grids
    cairo_set_source_rgb(cr, 0, 0, 0); 
    cairo_set_line_width(cr, 2);

    // Draw vertical lines
    for (int i = 1; i < SIZE; i++) {
        cairo_move_to(cr, 100 * i, 0);
        cairo_line_to(cr, 100 * i, 300); 
    }

    // Draw horizontal lines
    for (int i = 1; i < SIZE; i++) {
        cairo_move_to(cr, 0, 100 * i);
        cairo_line_to(cr, 300, 100 * i); 
    }

    // Stroke the lines to make them visible
    cairo_stroke(cr);
    return FALSE;
}

// Initialize game
void init_game() {
    currentPlayer = 1; // Player 1 starts
    game_active = 1; // Game is active
    for (int i = 0; i < SIZE; i++) {
        for (int j = 0; j < SIZE; j++) {
            board[i][j] = 0; // Reset board
            gtk_button_set_label(GTK_BUTTON(buttons[i][j]), "");
        }
    }
    gtk_label_set_text(GTK_LABEL(label), "Player 1 (X) Turn");
}

// Button of the grid is clicked
void on_button_clicked(GtkWidget *button, gpointer data) {
    if (!game_active) return; // Ignore clicks if game is over

    int index = GPOINTER_TO_INT(data);
    int row = index / SIZE; // Calculate row number
    int col = index % SIZE; // Calculate column number

    if (board[row][col] == 0) { // Check if the cell is empty
        board[row][col] = currentPlayer; //mark the board
        gtk_button_set_label(GTK_BUTTON(buttons[row][col]), (currentPlayer == 1) ? "X" : "O");
        check_winner();
        check_tie();

        if (game_active) { // Only switch turn if game is still active
            currentPlayer = (currentPlayer == 1) ? 2 : 1;
            gtk_label_set_text(GTK_LABEL(label), (currentPlayer == 1) ? "Player 1 (X) Turn" : "Player 2 (O) Turn");
        }
    }
}

// Check for a winner 
void check_winner() {
    // Check rows and columns 
    for (int i = 0; i < SIZE; i++) {
        //check rows
        if (board[i][0] == board[i][1] && board[i][1] == board[i][2] && board[i][0] != 0) {
            game_active = 0; // Stop the game
            gtk_label_set_text(GTK_LABEL(label), (board[i][0] == 1) ? "Player 1 (X) Wins!" : "Player 2 (O) Wins!"); //anounce winner
            return;
        }
        //check columns
        if (board[0][i] == board[1][i] && board[1][i] == board[2][i] && board[0][i] != 0) {
            game_active = 0; // Stop the game
            gtk_label_set_text(GTK_LABEL(label), (board[0][i] == 1) ? "Player 1 (X) Wins!" : "Player 2 (O) Wins!");
            return;
        }
    }

    //Check diagonals 
    if (board[0][0] == board[1][1] && board[1][1] == board[2][2] && board[0][0] != 0) {
        game_active = 0; // Stop the game
        gtk_label_set_text(GTK_LABEL(label), (board[0][0] == 1) ? "Player 1 (X) Wins!" : "Player 2 (O) Wins!");
        return;
    }
    if (board[0][2] == board[1][1] && board[1][1] == board[2][0] && board[0][2] != 0) {
        game_active = 0; // Stop the game
        gtk_label_set_text(GTK_LABEL(label), (board[0][2] == 1) ? "Player 1 (X) Wins!" : "Player 2 (O) Wins!");
        return;
    }
}

//check for tie
void check_tie() {
    
    if(!game_active) return;

    //Checks for empty cell
    int tie = 1; 
    for (int i = 0; i < SIZE; i++) {
        for (int j = 0; j < SIZE; j++) {
            if (board[i][j] == 0) {
                tie = 0; // Empty cell, not tie
                break;
            }
        }
        if (!tie) break; //Exit if empty cell found
    }
    // Scenario: tie 
    if (tie) {
        game_active = 0; // Stop the game
        gtk_label_set_text(GTK_LABEL(label), "It's a Tie!");
    }
}

// Reset the game
void reset_game() {
    init_game();
    gtk_widget_queue_draw(grid); // Refresh drawing area
    
}

// Switch to the game window
void two_player_button(GtkWidget *widget, gpointer data) {
    gtk_widget_hide(mainMenu);
    two_player_mode();
    init_game();
}

//one_player function to be added


// Switch back to the main menu
void main_menu_button(GtkWidget *widget, gpointer data) {
    gtk_widget_hide(gameWindow);
    main_menu();
}