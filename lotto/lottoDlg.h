
// lottoDlg.h: 헤더 파일
//

#pragma once


// ClottoDlg 대화 상자
class ClottoDlg : public CDialogEx
{
// 생성입니다.
public:
	ClottoDlg(CWnd* pParent = nullptr);	// 표준 생성자입니다.

// 대화 상자 데이터입니다.
#ifdef AFX_DESIGN_TIME
	enum { IDD = IDD_LOTTO_DIALOG };
#endif

	protected:
	virtual void DoDataExchange(CDataExchange* pDX);	// DDX/DDV 지원입니다.


// 구현입니다.
protected:
	HICON m_hIcon;

	// 생성된 메시지 맵 함수
	virtual BOOL OnInitDialog();
	afx_msg void OnSysCommand(UINT nID, LPARAM lParam);
	afx_msg void OnPaint();
	afx_msg HCURSOR OnQueryDragIcon();
	DECLARE_MESSAGE_MAP()
public:
	afx_msg void OnBnClickedCheck20();
	afx_msg void OnBnClickedCheck36();
	afx_msg void OnBnClickedCheck37();
	afx_msg void OnBnClickedCheck38();
	afx_msg void OnCbnSelchangeCombo1();
	CComboBox m_Combo;
	afx_msg void OnBnClickedButtLottoadd();
	afx_msg void OnEnChangeEdit1();
	afx_msg void OnBnClickedButtReset();
	afx_msg void OnBnClickedButtSelectall();
	CButton m_Check;
	;
	

};
