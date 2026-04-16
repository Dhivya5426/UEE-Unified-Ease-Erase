#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#ifdef _WIN32
#include <windows.h>
#define CLEAR "cls"
#else
#define CLEAR "clear"
#endif

// ─── Colors ───────────────────────────────────────────────
#define RESET   "\033[0m"
#define BOLD    "\033[1m"
#define RED     "\033[31m"
#define GREEN   "\033[32m"
#define YELLOW  "\033[33m"
#define CYAN    "\033[36m"
#define BLUE    "\033[34m"
#define MAGENTA "\033[35m"

// ─── Config Structure ─────────────────────────────────────
typedef struct {
    char device[64];
    char method[64];
    int  passes;
    int  verify;
    char output_dir[128];
} WipeConfig;

// ─── Utility ──────────────────────────────────────────────
void print_banner() {
    system(CLEAR);
    printf(CYAN BOLD);
    printf("╔══════════════════════════════════════════════════╗\n");
    printf("║       Unified Ease Erase (UEE) v1.0              ║\n");
    printf("║       Secure Data Wiping Tool  - Team Athena     ║\n");
    printf("╚══════════════════════════════════════════════════╝\n");
    printf(RESET "\n");
}

void loading_bar(const char* label, int steps) {
    printf(YELLOW "%s\n[" RESET, label);
    for (int i = 0; i <= steps; i++) {
        printf(GREEN "█" RESET);
        fflush(stdout);
#ifdef _WIN32
        Sleep(60);
#else
        usleep(60000);
#endif
    }
    printf("] " GREEN "Done!\n" RESET);
}

// ─── Certificate Generator ────────────────────────────────
void generate_certificate(WipeConfig* cfg) {
    char filename[256];
    time_t now = time(NULL);
    struct tm* t = localtime(&now);

    snprintf(filename, sizeof(filename), "%s/UEE_CERT_%04d%02d%02d_%02d%02d%02d.txt",
        cfg->output_dir,
        t->tm_year + 1900, t->tm_mon + 1, t->tm_mday,
        t->tm_hour, t->tm_min, t->tm_sec);

    FILE* f = fopen(filename, "w");
    if (!f) {
        // Try current directory if output_dir fails
        snprintf(filename, sizeof(filename), "UEE_CERT_%04d%02d%02d_%02d%02d%02d.txt",
            t->tm_year + 1900, t->tm_mon + 1, t->tm_mday,
            t->tm_hour, t->tm_min, t->tm_sec);
        f = fopen(filename, "w");
    }

    if (f) {
        fprintf(f, "==============================================\n");
        fprintf(f, "     UNIFIED EASE ERASE - WIPE CERTIFICATE   \n");
        fprintf(f, "==============================================\n");
        fprintf(f, "Team        : Athena\n");
        fprintf(f, "Tool        : UEE v1.0\n");
        fprintf(f, "----------------------------------------------\n");
        fprintf(f, "Device      : %s\n", cfg->device);
        fprintf(f, "Method      : %s\n", cfg->method);
        fprintf(f, "Passes      : %d\n", cfg->passes);
        fprintf(f, "Verified    : %s\n", cfg->verify ? "YES" : "NO");
        fprintf(f, "----------------------------------------------\n");
        char timebuf[64];
        strftime(timebuf, sizeof(timebuf), "%Y-%m-%d %H:%M:%S", t);
        fprintf(f, "Timestamp   : %s\n", timebuf);
        fprintf(f, "Status      : WIPE SUCCESSFUL (SIMULATED)\n");
        fprintf(f, "==============================================\n");
        fprintf(f, "NOTE: This is a prototype/demo certificate.\n");
        fprintf(f, "Production version uses GnuPG digital signing.\n");
        fprintf(f, "==============================================\n");
        fclose(f);
        printf(GREEN "\n✔ Certificate saved: %s\n" RESET, filename);
    } else {
        printf(RED "✘ Could not save certificate.\n" RESET);
    }
}

// ─── Wipe Simulation ──────────────────────────────────────
void simulate_wipe(WipeConfig* cfg) {
    printf(BOLD "\n--- Wipe Process Starting ---\n" RESET);
    printf("Device  : " CYAN "%s\n" RESET, cfg->device);
    printf("Method  : " CYAN "%s\n" RESET, cfg->method);
    printf("Passes  : " CYAN "%d\n\n" RESET, cfg->passes);

    for (int p = 1; p <= cfg->passes; p++) {
        char label[64];
        snprintf(label, sizeof(label), "Pass %d/%d (%s):", p, cfg->passes, cfg->method);
        loading_bar(label, 40);
    }

    if (cfg->verify) {
        loading_bar("Verifying wipe integrity:", 30);
    }

    printf(GREEN BOLD "\n✔ Wipe Complete!\n" RESET);
    generate_certificate(cfg);
}

// ─── Config File Reader ───────────────────────────────────
int load_config(const char* filepath, WipeConfig* cfg) {
    FILE* f = fopen(filepath, "r");
    if (!f) return 0;

    char line[256];
    while (fgets(line, sizeof(line), f)) {
        // Remove newline
        line[strcspn(line, "\n")] = 0;

        char key[64], value[128];
        if (sscanf(line, " \"device\" : \"%[^\"]\"", value) == 1)
            strncpy(cfg->device, value, sizeof(cfg->device));
        else if (sscanf(line, " \"method\" : \"%[^\"]\"", value) == 1)
            strncpy(cfg->method, value, sizeof(cfg->method));
        else if (sscanf(line, " \"passes\" : %d", &cfg->passes) == 1)
            ;
        else if (sscanf(line, " \"verify\" : %d", &cfg->verify) == 1)
            ;
        else if (sscanf(line, " \"output_dir\" : \"%[^\"]\"", value) == 1)
            strncpy(cfg->output_dir, value, sizeof(cfg->output_dir));
    }
    fclose(f);
    return 1;
}

// ─── Basic Mode ───────────────────────────────────────────
void basic_mode() {
    print_banner();
    printf(BOLD BLUE "[ BASIC MODE - TUI ]\n\n" RESET);

    WipeConfig cfg;
    memset(&cfg, 0, sizeof(cfg));
    strcpy(cfg.output_dir, ".");
    cfg.passes = 1;
    cfg.verify = 1;

    // Device
    printf("Enter device/drive name (e.g. SampleDrive_01): ");
    fgets(cfg.device, sizeof(cfg.device), stdin);
    cfg.device[strcspn(cfg.device, "\n")] = 0;

    // Method
    printf("\nSelect Wipe Method:\n");
    printf("  1. Fill with Zeros\n");
    printf("  2. Fill with Ones\n");
    printf("  3. DoD 5220.22M (3-pass)\n");
    printf("  4. Gutmann (35-pass)\n");
    printf("Choice [1-4]: ");

    int choice = 0;
    scanf("%d", &choice);
    getchar(); // flush newline

    switch (choice) {
        case 1: strcpy(cfg.method, "Fill with Zeros"); cfg.passes = 1; break;
        case 2: strcpy(cfg.method, "Fill with Ones");  cfg.passes = 1; break;
        case 3: strcpy(cfg.method, "DoD 5220.22M");    cfg.passes = 3; break;
        case 4: strcpy(cfg.method, "Gutmann");         cfg.passes = 35; break;
        default: strcpy(cfg.method, "Fill with Zeros"); cfg.passes = 1;
    }

    printf(RED BOLD "\n⚠ WARNING: THIS IS DESTRUCTIVE (SIMULATION MODE)\n" RESET);
    printf("Proceed? (y/n): ");
    char confirm;
    scanf(" %c", &confirm);
    getchar();

    if (confirm == 'y' || confirm == 'Y') {
        simulate_wipe(&cfg);
    } else {
        printf(YELLOW "Wipe cancelled.\n" RESET);
    }
}

// ─── Advanced Mode ────────────────────────────────────────
void advanced_mode() {
    print_banner();
    printf(BOLD MAGENTA "[ ADVANCED MODE - CLI ]\n\n" RESET);

    WipeConfig cfg;
    memset(&cfg, 0, sizeof(cfg));
    strcpy(cfg.output_dir, ".");

    char filepath[256];
    printf("Enter path to config file (or press Enter for 'config.json'): ");
    fgets(filepath, sizeof(filepath), stdin);
    filepath[strcspn(filepath, "\n")] = 0;

    if (strlen(filepath) == 0) strcpy(filepath, "config.json");

    printf(CYAN "Loading config from: %s\n" RESET, filepath);

    if (!load_config(filepath, &cfg)) {
        printf(RED "✘ Config file not found! Using defaults.\n" RESET);
        strcpy(cfg.device, "DefaultDevice");
        strcpy(cfg.method, "Fill with Zeros");
        cfg.passes = 1;
        cfg.verify = 1;
    } else {
        printf(GREEN "✔ Config loaded successfully!\n" RESET);
        printf("  Device : %s\n", cfg.device);
        printf("  Method : %s\n", cfg.method);
        printf("  Passes : %d\n", cfg.passes);
        printf("  Verify : %s\n\n", cfg.verify ? "Yes" : "No");
    }

    printf(RED BOLD "⚠ WARNING: THIS IS DESTRUCTIVE (SIMULATION MODE)\n" RESET);
    printf("Proceed? (y/n): ");
    char confirm;
    scanf(" %c", &confirm);
    getchar();

    if (confirm == 'y' || confirm == 'Y') {
        simulate_wipe(&cfg);
    } else {
        printf(YELLOW "Wipe cancelled.\n" RESET);
    }
}

// ─── Main Menu ────────────────────────────────────────────
int main() {
    // Enable ANSI colors on Windows
#ifdef _WIN32
    HANDLE hOut = GetStdHandle(STD_OUTPUT_HANDLE);
    DWORD dwMode = 0;
    GetConsoleMode(hOut, &dwMode);
    SetConsoleMode(hOut, dwMode | ENABLE_VIRTUAL_TERMINAL_PROCESSING);
#endif

    while (1) {
        print_banner();
        printf(BOLD "Select Mode:\n\n" RESET);
        printf("  " BLUE "[1]" RESET " Basic Mode    (TUI - Easy for all users)\n");
        printf("  " MAGENTA "[2]" RESET " Advanced Mode (CLI - For IT Admins)\n");
        printf("  " RED "[3]" RESET " Exit\n\n");
        printf("Choice: ");

        int choice;
        scanf("%d", &choice);
        getchar();

        switch (choice) {
            case 1: basic_mode(); break;
            case 2: advanced_mode(); break;
            case 3:
                printf(GREEN "\nThank you for using UEE - Team Athena!\n" RESET);
                return 0;
            default:
                printf(RED "Invalid choice.\n" RESET);
        }

        printf("\nPress Enter to return to main menu...");
        getchar();
    }

    return 0;
}
