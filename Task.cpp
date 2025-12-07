#include "Task.h"
#include <filesystem>
#include <fstream>
#include <algorithm>

void saveTasksToFile(const std::vector<Task>& tasks, const std::string& filename)
{
	std::ofstream ostream(filename);
	ostream << tasks.size();

	for (const Task& task : tasks) {
		std::string description = task.description;
		bool done = task.done;
		std::replace(description.begin(), description.end(), ' ', '_');
		ostream << '\n' << description << " " << done;
	}
}

std::vector<Task> loadTasksFromFile(const std::string& filename)
{
	if (!std::filesystem::exists(filename)) {
		return std::vector<Task>();
	}
	std::vector<Task> tasks;
	std::ifstream istream(filename);
	int n;
	istream >> n;

	for (int i = 0; i < n; i++) {
		std::string description;
		bool done;
		istream >> description >> done;
		std::replace(description.begin(), description.end(), '_', ' ');
		tasks.push_back(Task{ description, done });
	}
	return tasks;
}
