#include "display.h"

#define NOMINMAX
#ifndef _WIN32_WINNT
#define _WIN32_WINNT 0x0A00
#endif
#include <windows.h>
#include <GL/gl.h>
#include <iostream>
#include <algorithm>
#include <stdexcept>

namespace {

// Zona minima care contine toate celulele rosii (capete incluse).
struct Bounds {
    int firstRow, lastRow, firstCol, lastCol;

    bool empty() const { return lastRow < firstRow; }
    int rows() const { return lastRow - firstRow + 1; }
    int cols() const { return lastCol - firstCol + 1; }
};

Bounds findBounds(const Matrix &m) {
    Bounds b{m.rows, -1, m.cols, -1};
    for (int r = 0; r < m.rows; ++r)
        for (int c = 0; c < m.cols; ++c)
            if (m.at(r, c)) {
                b.firstRow = std::min(b.firstRow, r);
                b.lastRow = std::max(b.lastRow, r);
                b.firstCol = std::min(b.firstCol, c);
                b.lastCol = std::max(b.lastCol, c);
            }
    return b;
}

struct View {
    Matrix &matrix;
    Bounds bounds;
    HDC dc = nullptr;
    int width = 0;
    int height = 0;
public:
    View(Matrix& matrix,Bounds bounds,HDC dc):matrix(matrix),bounds(bounds),dc(dc) {}
};

// O celula = un texel. E mult mai rapid decat pana la 1.000.000 de patrate separate.
void uploadTexture(const Matrix &m, const Bounds &b) {
    std::vector<std::uint8_t> rgb(static_cast<std::size_t>(b.rows()) * b.cols() * 3, 0);
    std::size_t i = 0;
    for (int r = b.firstRow; r <= b.lastRow; ++r)
        for (int c = b.firstCol; c <= b.lastCol; ++c, i += 3)
            if (m.at(r, c)) rgb[i] = 255;

    GLuint texture;
    glGenTextures(1, &texture);
    glBindTexture(GL_TEXTURE_2D, texture);
    // NEAREST pastreaza marginile patratelor clare la marire.
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_NEAREST);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_NEAREST);
    glTexEnvi(GL_TEXTURE_ENV, GL_TEXTURE_ENV_MODE, GL_REPLACE);
    glPixelStorei(GL_UNPACK_ALIGNMENT, 1);
    glTexImage2D(GL_TEXTURE_2D, 0, GL_RGB, b.cols(), b.rows(), 0,
                 GL_RGB, GL_UNSIGNED_BYTE, rgb.data());
    glEnable(GL_TEXTURE_2D);
}

void draw(const View &v) {
    glViewport(0, 0, v.width, v.height);
    glClearColor(0, 0, 0, 1);
    glClear(GL_COLOR_BUFFER_BIT);

    if (!v.bounds.empty()) {
        const float cellWidth = static_cast<float>(v.width) / v.bounds.cols();
        const float cellHeight = static_cast<float>(v.height) / v.bounds.rows();
        const float right = cellWidth * v.bounds.cols();
        const float bottom = cellHeight * v.bounds.rows();

        // Coordonate in pixeli, cu linia 0 a matricii sus.
        glMatrixMode(GL_PROJECTION);
        glLoadIdentity();
        glOrtho(0, v.width, v.height, 0, -1, 1);

        glBegin(GL_QUADS);
        glTexCoord2f(0, 0); glVertex2f(0, 0);
        glTexCoord2f(1, 0); glVertex2f(right, 0);
        glTexCoord2f(1, 1); glVertex2f(right, bottom);
        glTexCoord2f(0, 1); glVertex2f(0, bottom);
        glEnd();

        const Matrix& matrix = v.matrix;
        glDisable(GL_TEXTURE_2D);
        glColor3f(0,0,0);
        glLineWidth(3);
        glBegin(GL_LINES);
        for (int r=0;r<matrix.rows;r++)
            for (int c=0;c<matrix.cols;c++) {
                GLfloat x1,y1,x2,y2;
                // din celula matrix[i][j] , verificam east si nord doar,sa nu desenam de 2 ori ceva
                if (c>0 && matrix.at(r,c)!=matrix.at(r,c-1)) {
                    x1 = static_cast<float>(c-1) * cellWidth;
                    y1 = static_cast<float>(r) * cellHeight;
                    x2 = static_cast<float>(c-1) * cellWidth;
                    y2 = static_cast<float>(r-1) * cellHeight;
                    glVertex2f(x1,y1);
                    glVertex2f(x2,y2);
                }
                if (r>0 && matrix.at(r,c)!=matrix.at(r-1,c)) {
                    x1 = static_cast<float>(c-1) * cellWidth;
                    y1 = static_cast<float>(r-1) * cellHeight;
                    x2 = static_cast<float>(c) * cellWidth;
                    y2 = static_cast<float>(r-1) * cellHeight;
                    glVertex2f(x1,y1);
                    glVertex2f(x2,y2);
                }
            }
        glEnd();
        glEnable(GL_TEXTURE_2D);
    }
    SwapBuffers(v.dc);
}

LRESULT CALLBACK windowProc(HWND window, UINT message, WPARAM wParam, LPARAM lParam) {
    auto *view = reinterpret_cast<View *>(GetWindowLongPtrW(window, GWLP_USERDATA));
    switch (message) {
        case WM_SIZE:
            if (view && wParam != SIZE_MINIMIZED) {
                view->width = std::max<int>(1, LOWORD(lParam));
                view->height = std::max<int>(1, HIWORD(lParam));
                InvalidateRect(window, nullptr, FALSE);
            }
            return 0;
        case WM_PAINT:
            ValidateRect(window, nullptr);
            if (view) draw(*view);
            return 0;
        case WM_ERASEBKGND:
            return 1;
        case WM_KEYDOWN:
            if (wParam == VK_ESCAPE) PostMessageW(window, WM_CLOSE, 0, 0);
            return 0;
        case WM_DESTROY:
            PostQuitMessage(0);
            return 0;
        default:
            return DefWindowProcW(window, message, wParam, lParam);
    }
}

} // namespace

void display(Matrix &matrix, int windowWidth, int windowHeight) {
    if (matrix.rows < 1 || matrix.cols < 1 ||
        matrix.rows > Matrix::MAX_SIZE || matrix.cols > Matrix::MAX_SIZE)
        throw std::invalid_argument("display: matricea trebuie sa fie intre 1x1 si 1000x1000");

    // Pixeli reali, fara scalarea facuta de Windows pe ecrane cu DPI mare. Trebuie setat pe tot
    // procesul: daca e doar pe thread, driverul OpenGL deseneaza la alta rezolutie decat fereastra.
    SetProcessDpiAwarenessContext(DPI_AWARENESS_CONTEXT_PER_MONITOR_AWARE_V2);

    const wchar_t *className = L"ProceduralGenerationDisplay";
    HINSTANCE instance = GetModuleHandleW(nullptr);
    WNDCLASSW wc{};
    wc.style = CS_OWNDC | CS_HREDRAW | CS_VREDRAW;
    wc.lpfnWndProc = windowProc;
    wc.hInstance = instance;
    wc.hCursor = LoadCursorW(nullptr, MAKEINTRESOURCEW(32512)); // IDC_ARROW
    wc.lpszClassName = className;
    RegisterClassW(&wc); // la al doilea apel clasa exista deja

    // Dimensiunea ceruta e a zonei de desenare, nu a ferestrei cu tot cu margini.
    RECT rect{0, 0, windowWidth, windowHeight};
    AdjustWindowRect(&rect, WS_OVERLAPPEDWINDOW, FALSE);
    HWND window = CreateWindowExW(0, className, L"Procedural Generation", WS_OVERLAPPEDWINDOW,
                                  CW_USEDEFAULT, CW_USEDEFAULT,
                                  rect.right - rect.left, rect.bottom - rect.top,
                                  nullptr, nullptr, instance, nullptr);
    if (!window) throw std::runtime_error("display: nu pot crea fereastra");

    View view(matrix,findBounds(matrix),GetDC(window));

    PIXELFORMATDESCRIPTOR pfd{};
    pfd.nSize = sizeof(pfd);
    pfd.nVersion = 1;
    pfd.dwFlags = PFD_DRAW_TO_WINDOW | PFD_SUPPORT_OPENGL | PFD_DOUBLEBUFFER;
    pfd.iPixelType = PFD_TYPE_RGBA;
    pfd.cColorBits = 24;
    const int format = ChoosePixelFormat(view.dc, &pfd);
    HGLRC context = nullptr;
    if (format && SetPixelFormat(view.dc, format, &pfd)) context = wglCreateContext(view.dc);
    if (!context || !wglMakeCurrent(view.dc, context)) {
        if (context) wglDeleteContext(context);
        DestroyWindow(window);
        MSG quit; // scoate WM_QUIT-ul pus de WM_DESTROY
        PeekMessageW(&quit, nullptr, WM_QUIT, WM_QUIT, PM_REMOVE);
        throw std::runtime_error("display: nu pot initializa OpenGL");
    }

    if (!view.bounds.empty()) uploadTexture(matrix, view.bounds);

    RECT client;
    GetClientRect(window, &client);
    view.width = std::max<int>(1, client.right);
    view.height = std::max<int>(1, client.bottom);
    SetWindowLongPtrW(window, GWLP_USERDATA, reinterpret_cast<LONG_PTR>(&view));
    ShowWindow(window, SW_SHOWNORMAL);

    MSG message;
    while (GetMessageW(&message, nullptr, 0, 0) > 0) {
        TranslateMessage(&message);
        DispatchMessageW(&message);
    }

    wglMakeCurrent(nullptr, nullptr);
    wglDeleteContext(context); // sterge si textura
}
