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
	wc.hIcon = LoadIcon(NULL, MAKEINTRESOURCE(IDI_ERROR)); //вариант 3
	wc.hCursor = LoadCursor(NULL, MAKEINTRESOURCE(IDC_ARROW));
	//wc.hbrBackground = (HBRUSH)(COLOR_WINDOW + 1);
	HBRUSH hbr;
	COLORREF color = RGB(0, 0, 255); //вариант 3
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
		(0x00000000L | 0x00C00000L | 0x00080000L | 0x00040000L | NULL | NULL), //вариант 3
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

	static HWND hButtonAdd;
	static HWND hButtonExit;
	static HWND hEdit[4];
	static HWND hListBox;
	static HWND hCheckBox[4];


#define IDC_BTN_ADD		151
#define IDC_EDIT1		152
#define IDC_LISTBOX		153
#define IDC_EDIT2		154
#define IDC_EDIT3		155
#define IDC_EDIT4		156
#define IDC_CHECK1		157
#define IDC_CHECK2		158
#define IDC_CHECK3		159
#define IDC_CHECK4		160

	switch (msg)
	{
	case WM_CREATE:
	{
		//Создаем CheckBox'ы
		for (int i = 0; i < 4; i++)
		{
			if (!(hCheckBox[i] = CreateWindowEx(0L, TEXT("BUTTON"), TEXT(""),
				BS_CHECKBOX | WS_CHILD | WS_VISIBLE, 5, 50 + i * 30, 25, 25, hWnd, (HMENU)(IDC_CHECK1 + i),
				g_hInst, NULL))) return (-1);
		}

		//Создаем Edit'ы
		for (int i = 0; i < 4; i++)
		{
			if (!(hEdit[i] = CreateWindowEx(0L, TEXT("EDIT"), TEXT("Редактор"),
				WS_CHILD | WS_VISIBLE | ES_LEFT | WS_BORDER, 40, 50 + i * 30, 160, 25, hWnd, (HMENU)(IDC_EDIT1 + i),
				g_hInst, NULL))) return (-1);
		}

		//Создаем ListBox
		if (!(hListBox = CreateWindowEx(0L, TEXT("ListBox"), TEXT("Список"),
			WS_CHILD | WS_BORDER | WS_VISIBLE | LBS_STANDARD | WS_VSCROLL,
			210, 50, 160, 115, hWnd, (HMENU)(IDC_LISTBOX), g_hInst, NULL))) return (-1);

		//Создаем Button'ы
		if (!(hButtonAdd = CreateWindowEx(0L, TEXT("Button"), TEXT("Выбор"),
			WS_CHILD | WS_BORDER | WS_VISIBLE | BS_PUSHBUTTON,
			100, 200, 100, 40, hWnd, (HMENU)(IDC_BTN_ADD), g_hInst, NULL))) return (-1);

		if (!(hButtonExit = CreateWindowEx(0, TEXT("Button"), TEXT("Выход"), WS_CHILD | WS_BORDER | WS_VISIBLE | BS_PUSHBUTTON,
			210, 200, 100, 40, hWnd, (HMENU)IDCANCEL, g_hInst, nullptr))) return -1;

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

		case IDC_BTN_ADD:
		{
			for (int i = 0; i < 4; i++) {
				// Проверяем состояние CheckBox'а
				LRESULT checkState = SendMessage(hCheckBox[i], BM_GETCHECK, 0, 0);

				if (checkState != BST_CHECKED) {
					// Получаем текст из Edit
					GetWindowText(hEdit[i], pszTextBuff, sizeof(pszTextBuff) / sizeof(TCHAR));

					// Добавляем в список
					SendMessage(hListBox, LB_ADDSTRING, 0, (LPARAM)pszTextBuff);
				}
			}
		}break;
		case IDC_CHECK1:
		{
			BOOL checked = IsDlgButtonChecked(hWnd, IDC_CHECK1);
			if (checked) {
				CheckDlgButton(hWnd, IDC_CHECK1, BST_UNCHECKED);
			}
			else {
				CheckDlgButton(hWnd, IDC_CHECK1, BST_CHECKED);
			}
		}break;
		case IDC_CHECK2:
		{
			BOOL checked = IsDlgButtonChecked(hWnd, IDC_CHECK2);
			if (checked) {
				CheckDlgButton(hWnd, IDC_CHECK2, BST_UNCHECKED);
			}
			else {
				CheckDlgButton(hWnd, IDC_CHECK2, BST_CHECKED);
			}
		}break;
		case IDC_CHECK3:
		{
			BOOL checked = IsDlgButtonChecked(hWnd, IDC_CHECK3);
			if (checked) {
				CheckDlgButton(hWnd, IDC_CHECK3, BST_UNCHECKED);
			}
			else {
				CheckDlgButton(hWnd, IDC_CHECK3, BST_CHECKED);
			}
		}break;
		case IDC_CHECK4:
		{
			BOOL checked = IsDlgButtonChecked(hWnd, IDC_CHECK4);
			if (checked) {
				CheckDlgButton(hWnd, IDC_CHECK4, BST_UNCHECKED);
			}
			else {
				CheckDlgButton(hWnd, IDC_CHECK4, BST_CHECKED);
			}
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
