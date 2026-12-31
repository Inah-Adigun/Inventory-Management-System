
#include <windows.h>
#include <commctrl.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#include "inventory.h"
#include "add_products.h"
#include "search_products.h"
#include "update_quantity.h"
#include "file_handling.h"

#define SIDEBAR_COLOR RGB(23, 36, 58)
#define BACKGROUND_COLOR RGB(241, 245, 249)
#define WHITE RGB(255, 255, 255)
#define SIDEBAR_WIDTH 250

/* Navigation IDs */
#define ID_DASHBOARD 101
#define ID_ADD_PRODUCT 102
#define ID_VIEW_PRODUCTS 103
#define ID_SEARCH_PRODUCT 104
#define ID_UPDATE_QUANTITY 105
#define ID_EXIT 106

/* Add Product IDs */
#define ID_PRODUCT_ID 201
#define ID_PRODUCT_NAME 202
#define ID_PRODUCT_PRICE 203
#define ID_PRODUCT_QUANTITY 204
#define ID_ADD_SUBMIT 205

/* Search IDs */
#define ID_SEARCH_ID 301
#define ID_SEARCH_BUTTON 302
#define ID_SEARCH_RESULT 303

/* Update Quantity IDs */
#define ID_UPDATE_ID 401
#define ID_UPDATE_AMOUNT 402
#define ID_INCREASE 403
#define ID_DECREASE 404

/* View Products ID */
#define ID_PRODUCTS_DISPLAY 501

int currentPage = ID_DASHBOARD;

LRESULT CALLBACK WindowProcedure(HWND, UINT, WPARAM, LPARAM);

/* This checks whether that a number contains no invalid characters */
int validNumber(char text[])
{
    char *end;

    strtol(text, &end, 10);

    while (isspace((unsigned char)*end))
        end++;

    return text[0] != '\0' && *end == '\0';
}

int validDecimal(char text[])
{
    char *end;

    strtod(text, &end);

    while (isspace((unsigned char)*end))
        end++;

    return text[0] != '\0' && *end == '\0';
}

/* This shows only the controls belonging to the selected page */
void showPageControls(HWND hwnd)
{
    int i;

    int controls[] = {
        ID_PRODUCT_ID,
        ID_PRODUCT_NAME,
        ID_PRODUCT_PRICE,
        ID_PRODUCT_QUANTITY,
        ID_ADD_SUBMIT,
        ID_PRODUCTS_DISPLAY,
        ID_SEARCH_ID,
        ID_SEARCH_BUTTON,
        ID_SEARCH_RESULT,
        ID_UPDATE_ID,
        ID_UPDATE_AMOUNT,
        ID_INCREASE,
        ID_DECREASE
    };

    for (i = 0; i < sizeof(controls) / sizeof(controls[0]); i++)
        ShowWindow(GetDlgItem(hwnd, controls[i]), SW_HIDE);

    if (currentPage == ID_ADD_PRODUCT)
    {
        ShowWindow(GetDlgItem(hwnd, ID_PRODUCT_ID), SW_SHOW);
        ShowWindow(GetDlgItem(hwnd, ID_PRODUCT_NAME), SW_SHOW);
        ShowWindow(GetDlgItem(hwnd, ID_PRODUCT_PRICE), SW_SHOW);
        ShowWindow(GetDlgItem(hwnd, ID_PRODUCT_QUANTITY), SW_SHOW);
        ShowWindow(GetDlgItem(hwnd, ID_ADD_SUBMIT), SW_SHOW);
    }

    else if (currentPage == ID_VIEW_PRODUCTS)
    {
        ShowWindow(GetDlgItem(hwnd, ID_PRODUCTS_DISPLAY), SW_SHOW);
    }

    else if (currentPage == ID_SEARCH_PRODUCT)
    {
        ShowWindow(GetDlgItem(hwnd, ID_SEARCH_ID), SW_SHOW);
        ShowWindow(GetDlgItem(hwnd, ID_SEARCH_BUTTON), SW_SHOW);
        ShowWindow(GetDlgItem(hwnd, ID_SEARCH_RESULT), SW_SHOW);
    }

    else if (currentPage == ID_UPDATE_QUANTITY)
    {
        ShowWindow(GetDlgItem(hwnd, ID_UPDATE_ID), SW_SHOW);
        ShowWindow(GetDlgItem(hwnd, ID_UPDATE_AMOUNT), SW_SHOW);
        ShowWindow(GetDlgItem(hwnd, ID_INCREASE), SW_SHOW);
        ShowWindow(GetDlgItem(hwnd, ID_DECREASE), SW_SHOW);
    }

    InvalidateRect(hwnd, NULL, TRUE);
}

/* This displays all products in the View Products page */
void refreshProducts(HWND hwnd)
{
    char output[10000] = "";
    char line[300];
    int i;

    if (productCount == 0)
    {
        strcpy(output, "No products recorded yet.");
    }
    else
    {
        snprintf(output, sizeof(output),
                 "%-8s %-30s %-15s %-10s\n\n",
                 "ID", "PRODUCT NAME", "PRICE", "QUANTITY");

        for (i = 0; i < productCount; i++)
        {
            snprintf(line, sizeof(line),
                     "%-8d %-30s %-15.2f %-10d\n",
                     products[i].id,
                     products[i].name,
                     products[i].price,
                     products[i].quantity);

            strncat(output, line,
                    sizeof(output) - strlen(output) - 1);
        }
    }

    SetWindowText(GetDlgItem(hwnd, ID_PRODUCTS_DISPLAY), output);
}

/* Adds a new product to the inventory */
void handleAddProduct(HWND hwnd)
{
    Product newProduct;
    char idText[30];
    char nameText[100];
    char priceText[30];
    char quantityText[30];
    char *end;

    GetDlgItemText(hwnd, ID_PRODUCT_ID, idText, sizeof(idText));
    GetDlgItemText(hwnd, ID_PRODUCT_NAME, nameText, sizeof(nameText));
    GetDlgItemText(hwnd, ID_PRODUCT_PRICE, priceText, sizeof(priceText));
    GetDlgItemText(hwnd, ID_PRODUCT_QUANTITY, quantityText, sizeof(quantityText));

    if (!validNumber(idText) ||
        !validDecimal(priceText) ||
        !validNumber(quantityText) ||
        nameText[0] == '\0')
    {
        MessageBox(hwnd,
                   "Please enter valid information in all fields.",
                   "Invalid Input",
                   MB_OK | MB_ICONWARNING);
        return;
    }

    newProduct.id = (int)strtol(idText, &end, 10);
    newProduct.price = strtod(priceText, &end);
    newProduct.quantity = (int)strtol(quantityText, &end, 10);

    strncpy(newProduct.name, nameText, sizeof(newProduct.name) - 1);
    newProduct.name[sizeof(newProduct.name) - 1] = '\0';

    int result = addProduct(newProduct);

    switch (result)
    {
        case PRODUCT_ADDED:
            saveRecords();

            MessageBox(hwnd,
                       "Product added successfully!",
                       "Success",
                       MB_OK | MB_ICONINFORMATION);

            SetDlgItemText(hwnd, ID_PRODUCT_ID, "");
            SetDlgItemText(hwnd, ID_PRODUCT_NAME, "");
            SetDlgItemText(hwnd, ID_PRODUCT_PRICE, "");
            SetDlgItemText(hwnd, ID_PRODUCT_QUANTITY, "");

            break;

        case INVALID_ID:
            MessageBox(hwnd, "Product ID must be greater than zero.",
                       "Invalid ID", MB_OK | MB_ICONWARNING);
            break;

        case DUPLICATE_ID:
            MessageBox(hwnd, "A product with this ID already exists.",
                       "Duplicate ID", MB_OK | MB_ICONWARNING);
            break;

        case EMPTY_NAME:
            MessageBox(hwnd, "Product name cannot be empty.",
                       "Invalid Name", MB_OK | MB_ICONWARNING);
            break;

        case INVALID_PRICE:
            MessageBox(hwnd, "Price cannot be negative.",
                       "Invalid Price", MB_OK | MB_ICONWARNING);
            break;

        case INVALID_QUANTITY:
            MessageBox(hwnd, "Quantity cannot be negative.",
                       "Invalid Quantity", MB_OK | MB_ICONWARNING);
            break;

        case INVENTORY_FULL:
            MessageBox(hwnd, "Inventory is full.",
                       "Inventory Full", MB_OK | MB_ICONWARNING);
            break;
    }

    refreshProducts(hwnd);
    InvalidateRect(hwnd, NULL, TRUE);
}

/* Searches for a product in the list/stock */
void handleSearch(HWND hwnd)
{
    char idText[30];
    char resultText[500];
    int id;
    int index;

    GetDlgItemText(hwnd, ID_SEARCH_ID, idText, sizeof(idText));

    if (!validNumber(idText))
    {
        MessageBox(hwnd, "Enter a valid product ID.",
                   "Invalid Input", MB_OK | MB_ICONWARNING);
        return;
    }

    id = atoi(idText);
    index = searchProduct(id);

    if (index == -1)
    {
        strcpy(resultText, "Product not found.");
    }
    else
    {
        snprintf(resultText, sizeof(resultText),
                 "Product Found!\r\n\r\n"
                 "ID: %d\r\n"
                 "Name: %s\r\n"
                 "Price: %.2f\r\n"
                 "Quantity: %d",
                 products[index].id,
                 products[index].name,
                 products[index].price,
                 products[index].quantity);
    }

    SetWindowText(GetDlgItem(hwnd, ID_SEARCH_RESULT), resultText);
}

/* Increases or decreases product quantity */
void handleUpdate(HWND hwnd, int operation)
{
    char idText[30];
    char amountText[30];

    int id;
    int amount;
    int result;

    GetDlgItemText(hwnd, ID_UPDATE_ID, idText, sizeof(idText));
    GetDlgItemText(hwnd, ID_UPDATE_AMOUNT, amountText, sizeof(amountText));

    if (!validNumber(idText) || !validNumber(amountText))
    {
        MessageBox(hwnd, "Enter a valid product ID and amount.",
                   "Invalid Input", MB_OK | MB_ICONWARNING);
        return;
    }

    id = atoi(idText);
    amount = atoi(amountText);

    result = updateQuantity(id, amount, operation);

    switch (result)
    {
        case QUANTITY_UPDATED:
            saveRecords();

            MessageBox(hwnd, "Quantity updated successfully!",
                       "Success", MB_OK | MB_ICONINFORMATION);

            SetDlgItemText(hwnd, ID_UPDATE_ID, "");
            SetDlgItemText(hwnd, ID_UPDATE_AMOUNT, "");
            break;

        case PRODUCT_NOT_FOUND:
            MessageBox(hwnd, "Product not found.",
                       "Not Found", MB_OK | MB_ICONWARNING);
            break;

        case INVALID_AMOUNT:
            MessageBox(hwnd, "Amount must be greater than zero.",
                       "Invalid Amount", MB_OK | MB_ICONWARNING);
            break;

        case INSUFFICIENT_STOCK:
            MessageBox(hwnd, "Not enough stock to decrease by that amount.",
                       "Insufficient Stock", MB_OK | MB_ICONWARNING);
            break;

        default:
            MessageBox(hwnd, "Unable to update quantity.",
                       "Error", MB_OK | MB_ICONWARNING);
            break;
    }

    refreshProducts(hwnd);
    InvalidateRect(hwnd, NULL, TRUE);
}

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

    HWND hwnd = CreateWindow(
        "Inventory System",
        "Inventory Management System",
        WS_OVERLAPPEDWINDOW,
        100, 100, 1200, 750,
        NULL, NULL, hInst, NULL
    );

    ShowWindow(hwnd, ncmdshow);
    UpdateWindow(hwnd);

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
    {
        case WM_CREATE:
        {
            /* Loads previously saved inventory */
            loadRecords();

            /* Sidebar navigation */
            CreateWindow("BUTTON", "Dashboard",
                WS_VISIBLE | WS_CHILD | BS_PUSHBUTTON,
                15, 120, 220, 38,
                hwnd, (HMENU)ID_DASHBOARD, NULL, NULL);

            CreateWindow("BUTTON", "Add Product",
                WS_VISIBLE | WS_CHILD | BS_PUSHBUTTON,
                15, 165, 220, 38,
                hwnd, (HMENU)ID_ADD_PRODUCT, NULL, NULL);

            CreateWindow("BUTTON", "View Products",
                WS_VISIBLE | WS_CHILD | BS_PUSHBUTTON,
                15, 210, 220, 38,
                hwnd, (HMENU)ID_VIEW_PRODUCTS, NULL, NULL);

            CreateWindow("BUTTON", "Search Product",
                WS_VISIBLE | WS_CHILD | BS_PUSHBUTTON,
                15, 255, 220, 38,
                hwnd, (HMENU)ID_SEARCH_PRODUCT, NULL, NULL);

            CreateWindow("BUTTON", "Update Quantity",
                WS_VISIBLE | WS_CHILD | BS_PUSHBUTTON,
                15, 300, 220, 38,
                hwnd, (HMENU)ID_UPDATE_QUANTITY, NULL, NULL);

            CreateWindow("BUTTON", "Exit",
                WS_VISIBLE | WS_CHILD | BS_PUSHBUTTON,
                15, 400, 220, 38,
                hwnd, (HMENU)ID_EXIT, NULL, NULL);

            /* Add Product controls */
            CreateWindow("EDIT", "", WS_CHILD | WS_BORDER | WS_TABSTOP,
                400, 150, 400, 32,
                hwnd, (HMENU)ID_PRODUCT_ID, NULL, NULL);

            CreateWindow("EDIT", "", WS_CHILD | WS_BORDER | WS_TABSTOP,
                400, 210, 400, 32,
                hwnd, (HMENU)ID_PRODUCT_NAME, NULL, NULL);

            CreateWindow("EDIT", "", WS_CHILD | WS_BORDER | WS_TABSTOP,
                400, 270, 400, 32,
                hwnd, (HMENU)ID_PRODUCT_PRICE, NULL, NULL);

            CreateWindow("EDIT", "", WS_CHILD | WS_BORDER | WS_TABSTOP,
                400, 330, 400, 32,
                hwnd, (HMENU)ID_PRODUCT_QUANTITY, NULL, NULL);

            CreateWindow("BUTTON", "Add Product",
                WS_CHILD | BS_PUSHBUTTON | WS_TABSTOP,
                400, 390, 150, 40,
                hwnd, (HMENU)ID_ADD_SUBMIT, NULL, NULL);

            /* View Products control */
            CreateWindow("EDIT", "",
                WS_CHILD | WS_BORDER | ES_MULTILINE |
                ES_READONLY | WS_VSCROLL,
                290, 120, 850, 500,
                hwnd, (HMENU)ID_PRODUCTS_DISPLAY, NULL, NULL);

            /* Search controls */
            CreateWindow("EDIT", "", WS_CHILD | WS_BORDER | WS_TABSTOP,
                400, 150, 400, 32,
                hwnd, (HMENU)ID_SEARCH_ID, NULL, NULL);

            CreateWindow("BUTTON", "Search",
                WS_CHILD | BS_PUSHBUTTON | WS_TABSTOP,
                400, 205, 120, 38,
                hwnd, (HMENU)ID_SEARCH_BUTTON, NULL, NULL);

            CreateWindow("EDIT", "",
                WS_CHILD | WS_BORDER | ES_MULTILINE | ES_READONLY,
                400, 270, 450, 180,
                hwnd, (HMENU)ID_SEARCH_RESULT, NULL, NULL);

            /* Update Quantity controls */
            CreateWindow("EDIT", "", WS_CHILD | WS_BORDER | WS_TABSTOP,
                400, 150, 400, 32,
                hwnd, (HMENU)ID_UPDATE_ID, NULL, NULL);

            CreateWindow("EDIT", "", WS_CHILD | WS_BORDER | WS_TABSTOP,
                400, 220, 400, 32,
                hwnd, (HMENU)ID_UPDATE_AMOUNT, NULL, NULL);

            CreateWindow("BUTTON", "Increase Stock",
                WS_CHILD | BS_PUSHBUTTON | WS_TABSTOP,
                400, 280, 180, 40,
                hwnd, (HMENU)ID_INCREASE, NULL, NULL);

            CreateWindow("BUTTON", "Decrease Stock",
                WS_CHILD | BS_PUSHBUTTON | WS_TABSTOP,
                600, 280, 180, 40,
                hwnd, (HMENU)ID_DECREASE, NULL, NULL);

            refreshProducts(hwnd);
            showPageControls(hwnd);

            break;
        }

        case WM_COMMAND:
        {
            int clickedButton = LOWORD(wp);
            int notification = HIWORD(wp);

            if (notification == BN_CLICKED)
            {
                if (clickedButton == ID_EXIT)
                {
                    DestroyWindow(hwnd);
                }

                else if (clickedButton == ID_DASHBOARD ||
                         clickedButton == ID_ADD_PRODUCT ||
                         clickedButton == ID_VIEW_PRODUCTS ||
                         clickedButton == ID_SEARCH_PRODUCT ||
                         clickedButton == ID_UPDATE_QUANTITY)
                {
                    currentPage = clickedButton;

                    if (currentPage == ID_VIEW_PRODUCTS)
                        refreshProducts(hwnd);

                    showPageControls(hwnd);
                }

                else if (clickedButton == ID_ADD_SUBMIT)
                {
                    handleAddProduct(hwnd);
                }

                else if (clickedButton == ID_SEARCH_BUTTON)
                {
                    handleSearch(hwnd);
                }

                else if (clickedButton == ID_INCREASE)
                {
                    handleUpdate(hwnd, INCREASE_STOCK);
                }

                else if (clickedButton == ID_DECREASE)
                {
                    handleUpdate(hwnd, DECREASE_STOCK);
                }
            }

            break;
        }

        case WM_PAINT:
        {
            PAINTSTRUCT ps;
            HDC hdc = BeginPaint(hwnd, &ps);

            RECT sidebar = {0, 0, SIDEBAR_WIDTH, 1200};

            HBRUSH brush = CreateSolidBrush(SIDEBAR_COLOR);
            FillRect(hdc, &sidebar, brush);
            DeleteObject(brush);

            SetBkMode(hdc, TRANSPARENT);
            SetTextColor(hdc, WHITE);

            TextOut(hdc, 20, 25,
                    "Inventory Management System", 28);

            TextOut(hdc, 20, 85, "MAIN MENU", 9);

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

            SetTextColor(hdc, SIDEBAR_COLOR);

            switch (currentPage)
            {
                case ID_DASHBOARD:
                    TextOut(hdc, 290, 40, "Dashboard", 9);
                    break;

                case ID_ADD_PRODUCT:
                    TextOut(hdc, 290, 40, "Add Product", 11);
                    break;

                case ID_VIEW_PRODUCTS:
                    TextOut(hdc, 290, 40, "View Products", 13);
                    break;

                case ID_SEARCH_PRODUCT:
                    TextOut(hdc, 290, 40, "Search Product", 14);
                    break;

                case ID_UPDATE_QUANTITY:
                    TextOut(hdc, 290, 40, "Update Quantity", 15);
                    break;
            }

            SelectObject(hdc, oldFont);
            DeleteObject(headingFont);

            SetTextColor(hdc, RGB(23, 36, 58));

            if (currentPage == ID_ADD_PRODUCT)
            {
                TextOut(hdc, 400, 125, "Product ID", 10);
                TextOut(hdc, 400, 185, "Product Name", 12);
                TextOut(hdc, 400, 245, "Price", 5);
                TextOut(hdc, 400, 305, "Quantity", 8);
            }

            else if (currentPage == ID_SEARCH_PRODUCT)
            {
                TextOut(hdc, 400, 125, "Enter Product ID", 16);
                TextOut(hdc, 400, 245, "Search Result", 13);
            }

            else if (currentPage == ID_UPDATE_QUANTITY)
            {
                TextOut(hdc, 400, 125, "Product ID", 10);
                TextOut(hdc, 400, 195, "Amount", 6);
            }

            else if (currentPage == ID_VIEW_PRODUCTS)
            {
                TextOut(hdc, 290, 85, "All products in your inventory", 30);
            }

            else if (currentPage == ID_DASHBOARD)
            {
                char productText[100];
                char stockText[100];
                int totalStock = 0;
                int i;

                for (i = 0; i < productCount; i++)
                    totalStock += products[i].quantity;

                SetTextColor(hdc, RGB(100, 116, 139));

                TextOut(hdc, 290, 85,
                        "Overview of your inventory", 26);

                RECT card1 = {290, 130, 560, 260};
                RECT card2 = {590, 130, 860, 260};

                HBRUSH cardBrush = CreateSolidBrush(WHITE);

                FillRect(hdc, &card1, cardBrush);
                FillRect(hdc, &card2, cardBrush);

                DeleteObject(cardBrush);

                SetTextColor(hdc, SIDEBAR_COLOR);

                snprintf(productText, sizeof(productText),
                         "Total Products: %d", productCount);

                snprintf(stockText, sizeof(stockText),
                         "Total Stock: %d", totalStock);

                TextOut(hdc, 315, 175, productText,
                        (int)strlen(productText));

                TextOut(hdc, 615, 175, stockText,
                        (int)strlen(stockText));
            }

            EndPaint(hwnd, &ps);
            break;
        }

        case WM_DESTROY:
            saveRecords();
            PostQuitMessage(0);
            break;

        default:
            return DefWindowProc(hwnd, msg, wp, lp);
    }

    return 0;
}
