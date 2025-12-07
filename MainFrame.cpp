#include "MainFrame.h"
#include <wx/wx.h>
#include <vector>
#include <string>
#include "Task.h"

MainFrame::MainFrame(const wxString& title) : wxFrame(nullptr, wxID_ANY, title){
	createControls();
	bindEventHandlers();
	addSavedTasks();
}

void MainFrame::createControls() {

	wxFont headlineFont(wxFontInfo(wxSize(0, 36)).Bold());
	wxFont mainFont(wxFontInfo(wxSize(0, 24)));

	m_panel = new wxPanel(this);
	m_panel->SetFont(mainFont);

	m_headlineText = new wxStaticText(m_panel, wxID_ANY, "To-Do List", wxPoint(0, 22), wxSize(800, -1), wxALIGN_CENTER_HORIZONTAL);
	m_headlineText->SetFont(headlineFont);
	// m_headlineText->SetBackgroundColour(*wxRED);

	m_inputField = new wxTextCtrl(m_panel, wxID_ANY, "", wxPoint(100, 80), wxSize(495, 35),wxTE_PROCESS_ENTER);
	m_addButton = new wxButton(m_panel, wxID_ANY, "Add", wxPoint(600, 80), wxSize(100, 35));
	m_checkListBox = new wxCheckListBox(m_panel, wxID_ANY, wxPoint(100, 120), wxSize(600, 400));
	m_clearButton = new wxButton(m_panel, wxID_ANY, "Clear All", wxPoint(100, 525), wxSize(300, 35));
	m_deleteButton = new wxButton(m_panel, wxID_ANY, "Delete Task", wxPoint(400,525), wxSize(300, 35));
}

void MainFrame::bindEventHandlers() {
	m_addButton->Bind(wxEVT_BUTTON, &MainFrame::onAddButtonClicked, this);
	m_inputField->Bind(wxEVT_TEXT_ENTER, &MainFrame::onInputEnter, this);
	m_checkListBox->Bind(wxEVT_KEY_DOWN, &MainFrame::onListKeyDown, this);
	m_deleteButton->Bind(wxEVT_BUTTON, &MainFrame::onDeleteButtonClicked, this);
	m_clearButton->Bind(wxEVT_BUTTON, &MainFrame::onClearButtonClicked, this);
	this->Bind(wxEVT_CLOSE_WINDOW, &MainFrame::onWindowClosed, this);
}

void MainFrame::addSavedTasks() {

	std::vector<Task> tasks = loadTasksFromFile("MyToDos.txt");
	for (const Task& task : tasks) {
		int index = m_checkListBox->GetCount();
		m_checkListBox->Insert(task.description, index);
		m_checkListBox->Check(index, task.done);
	}
}

// Event Handlers
void MainFrame::onAddButtonClicked(wxCommandEvent& evt) {
	addTaskFromInput();
	wxLogStatus("Add button Clicked");
}

void MainFrame::onInputEnter(wxCommandEvent& evt) {
	addTaskFromInput();
}

void MainFrame::onListKeyDown(wxKeyEvent& evt) {
	switch (evt.GetKeyCode()) {
	case WXK_DELETE:
		deleteSelectedTask();
		break;
	case WXK_UP:
		moveSelectedTask(-1);
		break;
	case WXK_DOWN:
		moveSelectedTask(+1);
		break;
	}
}

void MainFrame::onDeleteButtonClicked(wxCommandEvent& evt) {
	if (m_checkListBox->IsEmpty()) {
		return;
	}
	wxMessageDialog dialog(this, "Are you sure you want to delete this task", "Delete", wxYES_NO | wxCANCEL);
	int result = dialog.ShowModal();
	if (result == wxID_YES)
	{
		deleteSelectedTask();
	}
}

void MainFrame::onClearButtonClicked(wxCommandEvent& evt) {
	if (m_checkListBox->IsEmpty()) {
		return;
	}
	wxMessageDialog dialog(this, "Are you sure you want to clear all tasks?", "Clear", wxYES_NO | wxCANCEL);
	int result = dialog.ShowModal();

	if (result == wxID_YES) {
		m_checkListBox->Clear();
	} 
}

void MainFrame::onWindowClosed(wxCloseEvent& evt) {
	std::vector<Task> tasks;

	for (size_t  i = 0; i < m_checkListBox->GetCount(); i++) {
		Task task;
		task.description = m_checkListBox->GetString(i).ToStdString();
		task.done = m_checkListBox->IsChecked(i);
		tasks.push_back(task);
	}
	saveTasksToFile(tasks, "MyToDos.txt");
	evt.Skip();
}

// Helper methods
void MainFrame::addTaskFromInput() {
	wxString description = m_inputField->GetValue();
	if (!description.IsEmpty()) {
		m_checkListBox->Insert(description, m_checkListBox->GetCount());
		m_inputField->Clear();
	}
	m_inputField->SetFocus();
}

void MainFrame::deleteSelectedTask() {
	int selectedIndex = m_checkListBox->GetSelection();
	if (selectedIndex == wxNOT_FOUND) {
		return;
	}
	m_checkListBox->Delete(selectedIndex);
}

void MainFrame::moveSelectedTask(int offset) {
	int selectedIndex = m_checkListBox->GetSelection();
	if (selectedIndex == wxNOT_FOUND) {
		return;
	}
	size_t  newIndex = selectedIndex + offset;
	if (newIndex >= 0 && newIndex <= m_checkListBox->GetCount()) {
		swapTask(selectedIndex, newIndex);
		m_checkListBox->SetSelection(newIndex, true);
	}
}

void MainFrame::swapTask(int i, int j) {
	Task taskI{ m_checkListBox->GetString(i).ToStdString(),m_checkListBox->IsChecked(i) };
	Task taskJ{ m_checkListBox->GetString(j).ToStdString(),m_checkListBox->IsChecked(j) };

	m_checkListBox->SetString(i, taskJ.description);
	m_checkListBox->Check(i, taskJ.done);

	m_checkListBox->SetString(j, taskI.description);
	m_checkListBox->Check(j, taskI.done);

}
