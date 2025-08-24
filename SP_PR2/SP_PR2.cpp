#include <windows.h>
#include <tchar.h>
//-- Prototypes -------------------
LRESULT CALLBACK Pr2_WndProc(HWND, UINT, WPARAM, LPARAM);
//-- Global Variables ------------
LPCTSTR  g_lpszClassName = TEXT("sp_pr2_class");
LPCTSTR  g_lpszAplicationTitle = TEXT("Главное окно приложения. Программист <Мирзоева Ольга>");
LPCTSTR  g_lpszDestroyMessage = TEXT("Поступило сообщение WM_DESTROY, из обработчика "
	" которого и выполнен данный вывод. Сообщение поступило в связи "
	" с разрушением окна приложения");
HINSTANCE g_hInst;

// Головная функция
int APIENTRY _tWinMain(HINSTANCE hInstance, HINSTANCE hPrevInstance,
	LPTSTR lpszCmdLine, int nCmdShow)
{
	g_hInst = hInstance;
	WNDCLASSEX wc;
	MSG msg;
	HWND hWnd;
	memset(&wc, 0, sizeof(WNDCLASSEX));
	//ZeroMemory(&wc, sizeof(WNDCLASSEX));
	wc.cbSize = sizeof(WNDCLASSEX);
	wc.lpszClassName = g_lpszClassName;
	wc.lpfnWndProc = Pr2_WndProc;
	wc.style = CS_VREDRAW | CS_HREDRAW;
	wc.hInstance = hInstance;
	wc.hIcon = LoadIcon(NULL, MAKEINTRESOURCE(IDI_APPLICATION));
	wc.hCursor = LoadCursor(NULL, MAKEINTRESOURCE(IDC_ARROW));
	//wc.hbrBackground = (HBRUSH)(COLOR_WINDOW + 1);
	HBRUSH hbr;
	COLORREF color = RGB(255, 0, 0);
	hbr = CreateSolidBrush(color);
	wc.hbrBackground = hbr;
	wc.lpszMenuName = NULL;
	wc.cbClsExtra = 0;
	wc.cbWndExtra = 0;
	if (!RegisterClassEx(&wc))
	{
		MessageBox(NULL, TEXT("Ошибка регистрации класса окна!"),
			TEXT("Ошибка"), MB_OK | MB_ICONERROR);
		return FALSE;
	}
	hWnd = CreateWindowEx(NULL, g_lpszClassName, g_lpszAplicationTitle,
		WS_OVERLAPPEDWINDOW,
		600, 100, 500, 500,
		NULL, NULL, hInstance, NULL);
	if (!hWnd)
	{
		MessageBox(NULL, TEXT("Окно не создано!"),
			TEXT("Ошибка"), MB_OK | MB_ICONERROR);
		return FALSE;
	}
	ShowWindow(hWnd, nCmdShow);
	UpdateWindow(hWnd);
	while (GetMessage(&msg, NULL, 0, 0))
	{
		DispatchMessage(&msg);
		TranslateMessage(&msg);
	}
	return msg.wParam;
}

// Оконная процедура
LRESULT CALLBACK Pr2_WndProc(HWND hWnd, UINT msg, WPARAM wParam, LPARAM lParam)
{
	static HWND hButtonSave;
	static HWND hButtonAdd;
	static HWND hButtonExit;
	static HWND hEdit;
	static HWND hListBox;
#define IDC_BTN_SAVE	150
#define IDC_BTN_ADD		151
#define IDC_EDIT1		152
#define IDC_LISTBOX		153

	switch (msg)
	{
	case WM_CREATE:
	{
		if (!(hEdit = CreateWindowEx(0L, TEXT("Edit"), TEXT("Редактор"),
			WS_CHILD | WS_BORDER | WS_VISIBLE,
			20, 50, 160, 40, hWnd, (HMENU)(IDC_EDIT1), g_hInst, NULL))) return (-1);

		if (!(hListBox = CreateWindowEx(0L, TEXT("ListBox"), TEXT("Список"),
			WS_CHILD | WS_BORDER | WS_VISIBLE,
			190, 50, 160, 100, hWnd, (HMENU)(IDC_LISTBOX), g_hInst, NULL))) return (-1);

		if (!(hButtonSave = CreateWindowEx(0L, TEXT("Button"), TEXT("В Память"),
			WS_CHILD | WS_BORDER | WS_VISIBLE,
			20, 200, 100, 40, hWnd, (HMENU)(IDC_BTN_SAVE), g_hInst, NULL))) return (-1);

		if (!(hButtonAdd = CreateWindowEx(0L, TEXT("Button"), TEXT("В Список"),
			WS_CHILD | WS_BORDER | WS_VISIBLE,
			140, 200, 100, 40, hWnd, (HMENU)(IDC_BTN_ADD), g_hInst, NULL))) return (-1);
		if (!(hButtonExit = CreateWindowEx(0, TEXT("Button"), TEXT("Выход"), WS_CHILD | WS_VISIBLE,
			250, 200, 100, 40, hWnd, (HMENU)IDCANCEL, g_hInst, nullptr))) return -1;



		//LPCTSTR lpszCreateMessage = TEXT("Обработчик WM_CREATE");
		//MessageBox(hWnd, lpszCreateMessage, TEXT(""), MB_OK);

		return 3;
	}

	case WM_COMMAND:
	{
		int id = LOWORD(wParam);
		int notification = HIWORD(wParam);
		static TCHAR pszTextBuff[500];
		switch (id)
		{
		case IDCANCEL:
		{
			DestroyWindow(hWnd);
		}break;
		//			
		case IDC_BTN_SAVE:
		{
			int cch;
			cch = SendMessage(hEdit, WM_GETTEXT, (WPARAM)500, (LPARAM)pszTextBuff);
			if (cch == 0)
				MessageBox(hWnd, TEXT("Введите текст"), TEXT("Ошибка "), MB_OK);
			else
			{
				TCHAR Buff1[300] = { 0 };
				SYSTEMTIME st; GetLocalTime(&st);
				wsprintf(Buff1, TEXT("Время %d час. %d мин.\n"), st.wHour, st.wMinute);
				lstrcat(Buff1, TEXT("Текст в памяти: "));
				lstrcat(Buff1, pszTextBuff);
				MessageBox(hWnd, Buff1, TEXT("Время и содержимое буфера"), MB_OK);
			}

		}break;
		case IDC_BTN_ADD:
		{
			int index;
			index = SendMessage(hListBox, LB_ADDSTRING, (WPARAM)0, (LPARAM)pszTextBuff);
			if (index == LB_ERR) MessageBox(hWnd, TEXT("Ошибка в списке"), TEXT(""), MB_OK);
		}break;

		}

	}break;//WM_COMMAND


	case WM_LBUTTONDOWN:
	{

		LPCTSTR MessageLButton = TEXT("Обработка сообщения WM_LBUTTONDOWN,"
			" которое посылается в окно при щелчке 	левой кнопки мыши");
		HDC hdc;
		INT x, y;
		x = LOWORD(lParam); y = HIWORD(lParam);
		hdc = GetDC(hWnd);
		//TextOut(hdc, x, y, MessageLButton, lstrlen(MessageLButton)); // Вывод 	в контекст
		//Вывод текста с помощью функции DrawText
		RECT rect;
		rect.left = x;
		rect.top = y;
		rect.right = x + 300;
		rect.bottom = y + 100;
		DrawText(hdc, MessageLButton, -1, &rect, DT_LEFT | DT_WORDBREAK);
		ReleaseDC(hWnd, hdc);

	}break;

	case WM_PAINT: // Вывод при обновлении окна
	{
		HDC hDC;
		PAINTSTRUCT ps;
		hDC = BeginPaint(hWnd, &ps); // Получение контекста для
		// обновления окна
		TextOut(hDC, 10, 10, TEXT("Hello, World!"), 13); // Вывод 	в контекст
		EndPaint(hWnd, &ps); // Завершение обновления окна
	}break;
	case WM_DESTROY: // Завершение работы приложения
	{
		HDC hdc;
		hdc = GetDC(hWnd);
		TextOut(hdc, 110, 40, g_lpszDestroyMessage, lstrlen(g_lpszDestroyMessage)); // Вывод 	в контекст
		//	ReleaseDC(hWnd, hdc);
		MessageBox(hWnd, g_lpszDestroyMessage, TEXT("ИЗ WM_DESTROY"), MB_OK);
		ReleaseDC(hWnd, hdc);
		PostQuitMessage(0); // Посылка WM_QUIT приложению
	}break;

	default: // Вызов "Обработчика по умолчанию"
		return(DefWindowProc(hWnd, msg, wParam, lParam));
	}
	return 0;// Для ветвей с "break"
}

