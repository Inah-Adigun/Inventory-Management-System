#include <windows.h>
#include <commctrl.h>
#define SIDEBAR_COLOR RGB(23, 36, 58)
#define BACKGROUND_COLOR RGB(241, 245, 249)
#define WHITE RGB(255, 255, 255)
#define SIDEBAR_WIDTH 250

LRESULT CALLBACK WindowProcedure(HWND, UINT, WPARAM, LPARAM);

int WINAPI WinMain(HINSTANCE hInst, HINSTANCE hPrevInst,
                   LPSTR args, int ncmdshow)
{
    WNDCLASS wc = {0};

    wc.hbrBackground = CreateSolidBrush(BACKGROUND_COLOR);
    wc.hInstance = hInst;
    wc.lpszClassName = "Inventory System";
    wc.lpfnWndProc = WindowProcedure;
    wc.hCursor = LoadCursor(NULL, IDC_ARROW);

    RegisterClass(&wc);

    CreateWindow(
        "Inventory System",
        "Inventory Management System",
        WS_OVERLAPPEDWINDOW | WS_VISIBLE,
        100, 100, 1200, 750,
        NULL, NULL, hInst, NULL
    );

    MSG msg = {0};

    while (GetMessage(&msg, NULL, 0, 0))
    {
        TranslateMessage(&msg);
        DispatchMessage(&msg);
    }

    return 0;
}

LRESULT CALLBACK WindowProcedure(HWND hwnd, UINT msg,
                                 WPARAM wp, LPARAM lp)
{
    switch (msg)
    case WM_PAINT:
    {
        /*This creates a set area and sets the rectangle to 250 pixels (#define SIDEBAR_WIDTH 250)
        Fills it in dark navy blue from what we defined at the top (#define SIDEBAR_COLOR RGB(23, 36, 58)
        */
        PAINTSTRUCT ps;
        HDC hdc = BeginPaint(hwnd, &ps);
        RECT sidebar;
        sidebar.left = 0;
        sidebar.top = 0;
        sidebar.right = SIDEBAR_WIDTH;
        sidebar.bottom = 1200; //controls the length of the sidebar, the lower, the shorter.
        HBRUSH brush = CreateSolidBrush(SIDEBAR_COLOR);
        FillRect(hdc, &sidebar, brush); //Does the actual painting

        SetTextColor(hdc, WHITE);
        SetBkMode(hdc, TRANSPARENT);
        TextOut(hdc, 20, 25, "Inventory Management System", 28);
        TextOut(hdc, 20,100, "Main Menu", 9);
        TextOut(hdc, 20,150, "Add Product", 11);
        TextOut(hdc, 20,200, "View Products", 13);
        TextOut(hdc, 20,250, "Search Product", 14);
        TextOut(hdc, 20,300, "Update Quantity", 15);
        TextOut(hdc, 20,400, "Exit", 4);

        HFONT headingFont = CreateFont(
            30, 0, 0, 0, FW_BOLD,
            FALSE, FALSE, FALSE,
            DEFAULT_CHARSET,
            OUT_DEFAULT_PRECIS,
            CLIP_DEFAULT_PRECIS,
            DEFAULT_QUALITY,
            DEFAULT_PITCH,
            "Arial"
        );
        HFONT oldFont = SelectObject(hdc, headingFont);
        SetTextColor(hdc, RGB(23, 36, 58));
        TextOut(hdc, 290, 40, "Dashboard", 9);
        SelectObject(hdc, oldFont); //Gives Dashboard the unique font and size from the variable "headingFont" above

        SetTextColor(hdc, RGB(100, 116, 139));\
        TextOut(hdc, 290, 65, "Overview of your inventory", 26);

                                  /*THE THREE SUMMARY CARDS SHOWN IN THE DESIGN*/

        RECT card1 = {290, 120, 560, 250};
        HBRUSH cardBrush = CreateSolidBrush(WHITE);
        FillRect(hdc, &card1, cardBrush);
        DeleteObject(cardBrush);


        DeleteObject(headingFont); //Since the font change with Dashboard is done, this frees the memory used for the larger font
        DeleteObject(brush);
        EndPaint(hwnd, &ps);
        break;

        case WM_DESTROY:
            PostQuitMessage(0);
            break;
            

        default:
            return DefWindowProc(hwnd, msg, wp, lp);
    }

    return 0;
}