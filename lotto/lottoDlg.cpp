
// lottoDlg.cpp: 구현 파일
//

#include "pch.h"
#include "framework.h"
#include "lotto.h"
#include "lottoDlg.h"
#include "afxdialogex.h"

#ifdef _DEBUG
#define new DEBUG_NEW
#endif


// 응용 프로그램 정보에 사용되는 CAboutDlg 대화 상자입니다.

class CAboutDlg : public CDialogEx
{
public:
	CAboutDlg();

// 대화 상자 데이터입니다.
#ifdef AFX_DESIGN_TIME
	enum { IDD = IDD_ABOUTBOX };
#endif

	protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV 지원입니다.

// 구현입니다.
protected:
	DECLARE_MESSAGE_MAP()
};

CAboutDlg::CAboutDlg() : CDialogEx(IDD_ABOUTBOX)
{
}

void CAboutDlg::DoDataExchange(CDataExchange* pDX)
{
	CDialogEx::DoDataExchange(pDX);
}

BEGIN_MESSAGE_MAP(CAboutDlg, CDialogEx)
END_MESSAGE_MAP()


// ClottoDlg 대화 상자



ClottoDlg::ClottoDlg(CWnd* pParent /*=nullptr*/)
	: CDialogEx(IDD_LOTTO_DIALOG, pParent)
	
{
	m_hIcon = AfxGetApp()->LoadIcon(IDR_MAINFRAME);
}

void ClottoDlg::DoDataExchange(CDataExchange* pDX)
{
	CDialogEx::DoDataExchange(pDX);
	DDX_Control(pDX, IDC_COMBO1, m_Combo);
	DDX_Control(pDX, IDC_BUTT_LottoAdd, m_Check);
	
}

BEGIN_MESSAGE_MAP(ClottoDlg, CDialogEx)
	ON_WM_SYSCOMMAND()
	ON_WM_PAINT()
	ON_WM_QUERYDRAGICON()
	ON_CBN_SELCHANGE(IDC_COMBO1, &ClottoDlg::OnCbnSelchangeCombo1)
	ON_BN_CLICKED(IDC_BUTT_LottoAdd, &ClottoDlg::OnBnClickedButtLottoadd)
	ON_EN_CHANGE(IDC_EDIT1, &ClottoDlg::OnEnChangeEdit1)
	ON_BN_CLICKED(IDC_BUTT_Reset, &ClottoDlg::OnBnClickedButtReset)
	ON_BN_CLICKED(IDC_BUTT_SelectAll, &ClottoDlg::OnBnClickedButtSelectall)
END_MESSAGE_MAP()


// ClottoDlg 메시지 처리기

BOOL ClottoDlg::OnInitDialog()
{
	CDialogEx::OnInitDialog();

	srand((unsigned int)time(NULL));
	m_Combo.AddString(TEXT("1.숫자 선택"));
	m_Combo.AddString(TEXT("2.자동 선택"));
	// 시스템 메뉴에 "정보..." 메뉴 항목을 추가합니다.

	// IDM_ABOUTBOX는 시스템 명령 범위에 있어야 합니다.
	ASSERT((IDM_ABOUTBOX & 0xFFF0) == IDM_ABOUTBOX);
	ASSERT(IDM_ABOUTBOX < 0xF000);

	CMenu* pSysMenu = GetSystemMenu(FALSE);
	if (pSysMenu != nullptr)
	{
		BOOL bNameValid;
		CString strAboutMenu;
		bNameValid = strAboutMenu.LoadString(IDS_ABOUTBOX);
		ASSERT(bNameValid);
		if (!strAboutMenu.IsEmpty())
		{
			pSysMenu->AppendMenu(MF_SEPARATOR);
			pSysMenu->AppendMenu(MF_STRING, IDM_ABOUTBOX, strAboutMenu);
		}
	}

	// 이 대화 상자의 아이콘을 설정합니다.  응용 프로그램의 주 창이 대화 상자가 아닐 경우에는
	//  프레임워크가 이 작업을 자동으로 수행합니다.
	SetIcon(m_hIcon, TRUE);			// 큰 아이콘을 설정합니다.
	SetIcon(m_hIcon, FALSE);		// 작은 아이콘을 설정합니다.

	// TODO: 여기에 추가 초기화 작업을 추가합니다.


	return TRUE;  // 포커스를 컨트롤에 설정하지 않으면 TRUE를 반환합니다.
}

void ClottoDlg::OnSysCommand(UINT nID, LPARAM lParam)
{
	if ((nID & 0xFFF0) == IDM_ABOUTBOX)
	{
		CAboutDlg dlgAbout;
		dlgAbout.DoModal();
	}
	else
	{
		CDialogEx::OnSysCommand(nID, lParam);
	}
}

// 대화 상자에 최소화 단추를 추가할 경우 아이콘을 그리려면
//  아래 코드가 필요합니다.  문서/뷰 모델을 사용하는 MFC 애플리케이션의 경우에는
//  프레임워크에서 이 작업을 자동으로 수행합니다.

void ClottoDlg::OnPaint()
{
	if (IsIconic())
	{
		CPaintDC dc(this); // 그리기를 위한 디바이스 컨텍스트입니다.

		SendMessage(WM_ICONERASEBKGND, reinterpret_cast<WPARAM>(dc.GetSafeHdc()), 0);

		// 클라이언트 사각형에서 아이콘을 가운데에 맞춥니다.
		int cxIcon = GetSystemMetrics(SM_CXICON);
		int cyIcon = GetSystemMetrics(SM_CYICON);
		CRect rect;
		GetClientRect(&rect);
		int x = (rect.Width() - cxIcon + 1) / 2;
		int y = (rect.Height() - cyIcon + 1) / 2;

		// 아이콘을 그립니다.
		dc.DrawIcon(x, y, m_hIcon);
	}
	else
	{
		CDialogEx::OnPaint();
	}
}

// 사용자가 최소화된 창을 끄는 동안에 커서가 표시되도록 시스템에서
//  이 함수를 호출합니다.
HCURSOR ClottoDlg::OnQueryDragIcon()
{
	return static_cast<HCURSOR>(m_hIcon);
}



void ClottoDlg::OnCbnSelchangeCombo1()
{

}

void ClottoDlg::OnBnClickedButtLottoadd()
{


	// TODO: 여기에 컨트롤 알림 처리기 코드를 추가합니다.
	int nIndex = m_Combo.GetCurSel();
	if (nIndex == -1)//아무것도 선택안할시 리턴.
		return;
	if (nIndex == 1)//콤보박스 자동 선택일떄.
	{
		CString EditTexts[4]; // 에디트 1~4에 들어갈 문자열 저장

		for (int EditIdx = 0; EditIdx < 4; EditIdx++) // 에디트별로 반복
		{
			CString allLines; // 5줄 합친 문자열

			for (int line = 0; line < 5; line++) // A~E 라벨, 5줄
			{
				int nums[6] = { 0 };
				int count = 0;

				// 중복 없이 6개 번호 생성
				while (count < 6)
				{
					int num = (DWORD)rand() % 45 + 1;
					bool Chk = false;
					//중복 X
					for (int i = 0; i < count; i++)
					{
						if (nums[i] == num)//중복 발견
						{
							Chk = true;
							break;
						}
					}
					if (!Chk)//중복 없을시 배열 저장밑 개수증가.
					{
						nums[count] = num;
						count++;
					}
				}

				//오름차순
				for (int i = 0; i < 5; i++)
				{
					for (int j = i + 1; j < 6; j++)
					{
						if (nums[i] > nums[j])
						{
							int temp = nums[i];
							nums[i] = nums[j];
							nums[j] = temp;
						}
					}
				}

				//에디터 박스 로또 번호 줄마다 라벨 붙이기(A~E)
				CString lineLabel;
				switch (line)
				{
				case 0: lineLabel = L"A: "; break;
				case 1: lineLabel = L"B: "; break;
				case 2: lineLabel = L"C: "; break;
				case 3: lineLabel = L"D: "; break;
				case 4: lineLabel = L"E: "; break;
				}
				//라벨과 번호들을 한 줄 문자열로 조합.
				CString lineStr = lineLabel;
				for (int i = 0; i < 6; i++)
				{
					CString tmp;
					tmp.Format(L"%2d ", nums[i]);
					lineStr += tmp;
				}
				//5줄 합친 전체 문자열에 누적.
				allLines += lineStr;
			}
			//완성된 문자열 에디트 박스 배열에 저장
			EditTexts[EditIdx] = allLines;
		}
		/* 내가 산 로또 번호 출력하기*/
		int lotto[6] = { 0 };
		int count = 0;
		while (count < 6)
		{
			int num = (DWORD)rand() % 45 + 1;
			bool Chk = false;
			for (int i = 0; i < count; i++)
			{
				if (lotto[i] == num)
				{
					Chk = true;
					break;
				}
			}
			if (!Chk)
			{
				lotto[count++] = num;
			}
		}
		// 정렬
		for (int i = 0; i < 5; i++)
		{
			for (int j = i + 1; j < 6; j++)
			{
				if (lotto[i] > lotto[j])
				{
					int temp = lotto[i];
					lotto[i] = lotto[j];
					lotto[j] = temp;
				}
			}
		}

		CString LottoNum = L"내가 산 번호: ";
		for (int i = 0; i < 6; i++)
		{
			CString tmp;
			tmp.Format(L"%2d ", lotto[i]);
			LottoNum += tmp;
		}


		// 에디트 컨트롤에 각각 출력
		SetDlgItemText(IDC_EDIT1, EditTexts[0]);
		SetDlgItemText(IDC_EDIT2, EditTexts[1]);
		SetDlgItemText(IDC_EDIT3, EditTexts[2]);
		SetDlgItemText(IDC_EDIT4, EditTexts[3]);
		//스태틱 박스에 내가 산 번호 출력.
		SetDlgItemText(IDC_STATIC_NUM, LottoNum);
	}


	else if (nIndex == 0)//콤보박스 숫자 선택일떄.
	{

		int lotto[6] = { 0 };
		int count = 0;
		//45개 체크박스 체크된 번호 찾기
		for (int i = 0; i < 45; i++)
		{
			if (IsDlgButtonChecked(IDC_CHECK1 + i))  //체크할 경우.
			{
				if (count < 6)
				{
					lotto[count++] = i + 1; //선택한 번호 저장
				}

			}

		}
		//6개이상 혹은 이하로 선택시 메세지박스 출력.
		if (count != 6)
		{
			AfxMessageBox(L"번호는 6개를 선택해야 합니다!");
			return;
		}

		//선택한 번호 오름차순 정렬
		for (int i = 0; i < 5; i++)
		{
			for (int j = i + 1; j < 6; j++)
			{
				if (lotto[i] > lotto[j])
				{
					int temp = lotto[i];
					lotto[i] = lotto[j];
					lotto[j] = temp;
				}
			}
		}

		//내가 산번호 문자열 생성
		CString LottNum = L"내가 산 번호";
		for (int i = 0; i < 6; i++)
		{
			CString tmp;
			tmp.Format(L"%2d ", lotto[i]);
			LottNum += tmp;
		}
		SetDlgItemText(IDC_STATIC_NUM, LottNum);
	}
	//에디터 박스 랜덤 숫자 생성하기
	CString EditTexts[4];
	//에디터박스 4개 생성
	for (int EditIdx = 0; EditIdx < 4; EditIdx++)
	{
		CString allLines;

		//숫자 6개 5줄 생성하기
		for (int line = 0; line < 5; line++)
		{
			int nums[6] = { 0 };
			int ran = 0;
			//중복 X
			while (ran < 6)
			{
				int num = rand() % 45 + 1;
				bool Chk = false;
				for (int i = 0; i < ran; i++)
				{
					if (nums[i] == num)
					{
						Chk = true;
						break;
					}
				}
				if (!Chk)
					nums[ran++] = num;
			}
			//오름차순 정렬
			for (int i = 0; i < 5; i++)
			{
				for (int j = i + 1; j < 6; j++)
				{
					if (nums[i] > nums[j])
					{
						int temp = nums[i];
						nums[i] = nums[j];
						nums[j] = temp;
					}
				}
			}
			//에디터 박스 로또 번호 줄마다 라벨 붙이기(A~E)
			CString linelabel;
			switch (line)
			{
			case 0:
				linelabel = L"A:";
				break;
			case 1:
				linelabel = L"B:";
				break;
			case 2:
				linelabel = L"C:";
				break;
			case 3:
				linelabel = L"D:";
				break;
			case 4:
				linelabel = L"E:";
				break;
			}
			//라벨과 번호들을 한 줄 문자열로 조합.
			CString lineStr = linelabel;
			for (int i = 0; i < 6; i++)
			{
				CString tmp;
				tmp.Format(L"%2d ", nums[i]);
				lineStr += tmp;
			}
			lineStr += L"\r\n";

			allLines += lineStr;
		}
		EditTexts[EditIdx] = allLines;
	}
	SetDlgItemText(IDC_EDIT1, EditTexts[0]);
	SetDlgItemText(IDC_EDIT2, EditTexts[1]);
	SetDlgItemText(IDC_EDIT3, EditTexts[2]);
	SetDlgItemText(IDC_EDIT4, EditTexts[3]);

}

void ClottoDlg::OnEnChangeEdit1()
{
	
	// TODO:  RICHEDIT 컨트롤인 경우, 이 컨트롤은
	// CDialogEx::OnInitDialog() 함수를 재지정 
	//하고 마스크에 OR 연산하여 설정된 ENM_CHANGE 플래그를 지정하여 CRichEditCtrl().SetEventMask()를 호출하지 않으면
	// ENM_CHANGE가 있으면 마스크에 ORed를 플래그합니다.
	

	// TODO:  여기에 컨트롤 알림 처리기 코드를 추가합니다.
}

void ClottoDlg::OnBnClickedButtReset()
{
	for (int i = 0; i < 45; i++)
	{
		int nID = IDC_CHECK1 + i;
		CButton* pButton = (CButton*)GetDlgItem(nID);
		CheckDlgButton(nID, FALSE);
	}
	// TODO: 여기에 컨트롤 알림 처리기 코드를 추가합니다.
}

void ClottoDlg::OnBnClickedButtSelectall()
{
	// TODO: 여기에 컨트롤 알림 처리기 코드를 추가합니다.
	for (int i = 0; i < 45; i++)
	{
		int nID = IDC_CHECK1 + i;
		CButton* pButton = (CButton*)GetDlgItem(nID);
		CheckDlgButton(nID, TRUE);
	}
}
