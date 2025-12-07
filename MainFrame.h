#pragma once
#include <wx/wx.h>

class MainFrame : public wxFrame
{
public:
	MainFrame(const wxString& title);
private:
	void createControls();
	void bindEventHandlers();
	void addSavedTasks();

	// Event Handlers
	void onAddButtonClicked(wxCommandEvent& evt);
	void onInputEnter(wxCommandEvent& evt);
	void onListKeyDown(wxKeyEvent& evt);
	void onDeleteButtonClicked(wxCommandEvent& evt);
	void onClearButtonClicked(wxCommandEvent& evt);
	void onWindowClosed(wxCloseEvent& evt);

	// Helper methods
	void addTaskFromInput();
	void deleteSelectedTask();
	void moveSelectedTask(int offset);
	void swapTask(int i, int j);

private:
	wxPanel* m_panel;
	wxStaticText* m_headlineText;
	wxTextCtrl* m_inputField;
	wxButton* m_addButton;
	wxCheckListBox* m_checkListBox;
	wxButton* m_clearButton;
	wxButton* m_deleteButton;
};

