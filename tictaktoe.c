#include <gtk/gtk.h>

#define SIZE 3

// Global variables
GtkWidget *buttons[SIZE][SIZE];
GtkWidget *label;
GtkWidget *mainMenu;
GtkWidget *gameWindow;
GtkWidget *grid; // Define the grid for the Tic Tac Toe buttons
int board[SIZE][SIZE];
int currentPlayer; // 1 for Player 1 (X), 2 for Player 2 (O)
int game_active; // To track if the game is active

// Function prototypes
void init_game();
void on_button_clicked(GtkWidget *button, gpointer data);
void check_winner();
void reset_game();
void switch_to_game(GtkWidget *widget, gpointer data);
void switch_to_menu(GtkWidget *widget, gpointer data);
void create_game_window();
void create_main_menu();
void apply_css();
static gboolean draw_grid(GtkWidget *widget, cairo_t *cr, gpointer data);

int main(int argc, char *argv[]) {
    gtk_init(&argc, &argv);
    
    create_main_menu();
    
    gtk_main();
    return 0;
}

// Apply CSS for styling
void apply_css() {
    GtkCssProvider *provider = gtk_css_provider_new();
    gtk_css_provider_load_from_data(provider, 
        "label { font-size: 24px; font-weight: bold; }" // Bigger and bold header
        "button { font-size: 20px; padding: 0; }" // Bigger buttons with no padding
        , -1, NULL);
    
    gtk_style_context_add_provider_for_screen(gdk_screen_get_default(), GTK_STYLE_PROVIDER(provider), GTK_STYLE_PROVIDER_PRIORITY_USER);
    g_object_unref(provider);
}

// Create main menu
void create_main_menu() {
    mainMenu = gtk_window_new(GTK_WINDOW_TOPLEVEL);
    gtk_window_set_title(GTK_WINDOW(mainMenu), "Tic Tac Toe");
    gtk_window_set_default_size(GTK_WINDOW(mainMenu), 300, 200);
    gtk_window_set_resizable(GTK_WINDOW(mainMenu), FALSE);

    GtkWidget *vbox = gtk_box_new(GTK_ORIENTATION_VERTICAL, 10);
    GtkWidget *headerLabel = gtk_label_new("TIC TAC TOE"); // Capitalized header
    GtkWidget *onePlayerButton = gtk_button_new_with_label("One Player");
    GtkWidget *twoPlayerButton = gtk_button_new_with_label("Two Player");

    g_signal_connect(onePlayerButton, "clicked", G_CALLBACK(switch_to_game), NULL);
    g_signal_connect(twoPlayerButton, "clicked", G_CALLBACK(switch_to_game), NULL);

    gtk_box_pack_start(GTK_BOX(vbox), headerLabel, TRUE, TRUE, 0);
    gtk_box_pack_start(GTK_BOX(vbox), onePlayerButton, TRUE, TRUE, 0);
    gtk_box_pack_start(GTK_BOX(vbox), twoPlayerButton, TRUE, TRUE, 0);

    gtk_container_add(GTK_CONTAINER(mainMenu), vbox);
    g_signal_connect(mainMenu, "destroy", G_CALLBACK(gtk_main_quit), NULL);
    
    gtk_widget_show_all(mainMenu);
    apply_css(); // Apply CSS styles
}

// Create game window
void create_game_window() {
    gameWindow = gtk_window_new(GTK_WINDOW_TOPLEVEL);
    gtk_window_set_title(GTK_WINDOW(gameWindow), "Tic Tac Toe");
    gtk_window_set_default_size(GTK_WINDOW(gameWindow), 400, 500); // Increase window size
    gtk_window_set_resizable(GTK_WINDOW(gameWindow), FALSE);
    
    GtkWidget *vbox = gtk_box_new(GTK_ORIENTATION_VERTICAL, 10);
    GtkWidget *headerLabel = gtk_label_new("TIC TAC TOE"); // Capitalized header
    label = gtk_label_new("Player 1 (X) Turn");

    gtk_box_pack_start(GTK_BOX(vbox), headerLabel, TRUE, TRUE, 0);
    gtk_box_pack_start(GTK_BOX(vbox), label, TRUE, TRUE, 0);
    
    // Create a grid layout for the buttons
    GtkWidget *gridContainer = gtk_grid_new();
    gtk_box_pack_start(GTK_BOX(vbox), gridContainer, TRUE, TRUE, 0);
    
    // Create buttons for the Tic Tac Toe grid
    for (int i = 0; i < SIZE; i++) {
        for (int j = 0; j < SIZE; j++) {
            buttons[i][j] = gtk_button_new_with_label("");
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
    
    // Add restart and menu buttons
    GtkWidget *restartButton = gtk_button_new_with_label("Restart");
    g_signal_connect(restartButton, "clicked", G_CALLBACK(reset_game), NULL);
    
    GtkWidget *menuButton = gtk_button_new_with_label("Back to Menu");
    g_signal_connect(menuButton, "clicked", G_CALLBACK(switch_to_menu), NULL);
    
    gtk_box_pack_start(GTK_BOX(vbox), restartButton, TRUE, TRUE, 0);
    gtk_box_pack_start(GTK_BOX(vbox), menuButton, TRUE, TRUE, 0);
    
    gtk_container_add(GTK_CONTAINER(gameWindow), vbox);
    g_signal_connect(gameWindow, "destroy", G_CALLBACK(gtk_main_quit), NULL);

    gtk_widget_show_all(gameWindow);
    apply_css(); // Apply CSS styles
}

// Draw grid lines on the drawing area
static gboolean draw_grid(GtkWidget *widget, cairo_t *cr, gpointer data) {
    // Set color for grid lines
    cairo_set_source_rgb(cr, 0, 0, 0); // Black color
    cairo_set_line_width(cr, 2);

    // Draw vertical lines
    for (int i = 1; i < SIZE; i++) {
        cairo_move_to(cr, 100 * i, 0);
        cairo_line_to(cr, 100 * i, 300); // Adjust height as necessary
    }

    // Draw horizontal lines
    for (int i = 1; i < SIZE; i++) {
        cairo_move_to(cr, 0, 100 * i);
        cairo_line_to(cr, 300, 100 * i); // Adjust width as necessary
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

// Handle button clicks
void on_button_clicked(GtkWidget *button, gpointer data) {
    if (!game_active) return; // Ignore clicks if game is over

    int index = GPOINTER_TO_INT(data);
    int row = index / SIZE;
    int col = index % SIZE;

    if (board[row][col] == 0) { // Check if the cell is empty
        board[row][col] = currentPlayer;
        gtk_button_set_label(GTK_BUTTON(buttons[row][col]), (currentPlayer == 1) ? "X" : "O");
        check_winner();
        if (game_active) { // Only switch turn if game is still active
            currentPlayer = (currentPlayer == 1) ? 2 : 1;
            gtk_label_set_text(GTK_LABEL(label), (currentPlayer == 1) ? "Player 1 (X) Turn" : "Player 2 (O) Turn");
        }
    }
}

// Check for a winner
void check_winner() {
    for (int i = 0; i < SIZE; i++) {
        if (board[i][0] == board[i][1] && board[i][1] == board[i][2] && board[i][0] != 0) {
            game_active = 0; // Stop the game
            gtk_label_set_text(GTK_LABEL(label), (board[i][0] == 1) ? "Player 1 (X) Wins!" : "Player 2 (O) Wins!");
            return;
        }
        if (board[0][i] == board[1][i] && board[1][i] == board[2][i] && board[0][i] != 0) {
            game_active = 0; // Stop the game
            gtk_label_set_text(GTK_LABEL(label), (board[0][i] == 1) ? "Player 1 (X) Wins!" : "Player 2 (O) Wins!");
            return;
        }
    }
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
    
    // Check for a tie
    int tie = 1;
    for (int i = 0; i < SIZE; i++) {
        for (int j = 0; j < SIZE; j++) {
            if (board[i][j] == 0) {
                tie = 0; // Found an empty cell
                break;
            }
        }
    }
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
void switch_to_game(GtkWidget *widget, gpointer data) {
    gtk_widget_hide(mainMenu);
    create_game_window();
    init_game();
}

// Switch back to the main menu
void switch_to_menu(GtkWidget *widget, gpointer data) {
    gtk_widget_hide(gameWindow);
    create_main_menu();
}