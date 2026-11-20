#pragma once
#include "data.h"
#include <iostream>
#include <sstream>

namespace Database {
	const std::string noPathError = "You have not redeemed path";
	const std::string noSavedValueError = "There is no saved value in path you redeemed";
	const std::string noValueError = "You have not redeemed the value";



	std::vector<std::string> split(const std::string& text, char delimiter) {
		std::vector<std::string> parts;
		std::size_t start = 0;
		std::size_t pos;

		while ((pos = text.find(delimiter, start)) != std::string::npos) {
			parts.push_back(text.substr(start, pos - start));
			start = pos + 1;
		}

		parts.push_back(text.substr(start)); // text after the last delimiter
		return parts;
	}

	void DebugValue(const std::string& key, const Value& value) {
		std::cout << key + " : ";

		std::visit([](const auto& item) {
			using T = std::decay_t<decltype(item)>;

			if (std::is_same_v<T, bool>) {
				std::cout << std::boolalpha << item;
			}
			else {
				std::cout << item;
			}
			}, value);


		std::cout << '\n';
	}

	std::string getPath(std::vector<std::string>& arguments) {
		std::string path;
		int i = 0;
		for (i; i < arguments.size(); i++)
		{
			if (arguments[i] != "")
			{
				path = arguments[i];
				break;
			}
		}

		for (i; i >= 0; i--)
		{
			arguments.erase(arguments.begin() + i);
		}

		return path;
	}



#pragma region Commands

	class Command {
	protected:
		Container& container;

	public:
		Command(Container& container) : container(container) {
		}
		~Command() = default;

		virtual int startCommand(std::vector<std::string>& arguments) = 0;
		virtual std::string getError(int errorCode) = 0;
	};



	class GetCommand : public Command {
	public:
		using Command::Command;
		~GetCommand() = default;

		int startCommand(std::vector<std::string>& arguments) override {
			if (arguments.size() < 1)
				return 1;

			std::string path = getPath(arguments);
			if (path == "")
				return 1;

			Value* pValue = nullptr;
			if (!container.tryToGetValue(path, pValue))
				return 2;

			DebugValue(path, *pValue);
			return 0;
		}

		std::string getError(int errorCode) override
		{
			switch (errorCode)
			{
			case 1:
				return noPathError;
			case 2:
				return noSavedValueError;
			}

			return "";
		}
	};

	class SetCommand : public Command {
	public:
		using Command::Command;
		~SetCommand() = default;

		int startCommand(std::vector<std::string>& arguments) override {
			if (arguments.size() < 1)
				return 1;
			else if (arguments.size() < 2)
				return 2;

			std::string path = getPath(arguments);
			if (path == "")
				return 1;

			std::string text;
			for (std::string argument : arguments)
			{
				if (text != "")
					text += " ";
				text += argument;
			}

			if (text == "true" || text == "True") {
				writeValue(path, true);
			}
			else if (text == "false" || text == "False") {
				writeValue(path, false);
			}
			else {
				try {
					std::size_t pos = 0;
					int number = std::stoi(text, &pos);

					if (pos == text.size()) {
						writeValue(path, number);
						return 0;
					}
				}
				catch (const std::exception&) {
					// Try a float or store the value as text below.
				}

				try {
					std::size_t pos = 0;
					float number = std::stof(text, &pos);

					if (pos == text.size()) {
						writeValue(path, number);
					}
					else {
						writeValue(path, text);
					}
				}
				catch (const std::exception&) {
					writeValue(path, text);
				}
			}

			return 0;
		}

		template<Savable T>
		void writeValue(std::string& key, T value) {
			container.setValue(key, value);
		}

		std::string getError(int errorCode) override
		{
			switch (errorCode)
			{
			case 1:
				return noPathError;
			case 2:
				return noValueError;
			}

			return "";
		}
	};

	class RemoveCommand : public Command {
	public:
		using Command::Command;
		~RemoveCommand() = default;

		int startCommand(std::vector<std::string>& arguments) override {
			if (arguments.size() < 1)
				return 1;

			std::string path = getPath(arguments);
			if (path == "")
				return 1;

			container.RemoveValue(path);
			return 0;
		}

		std::string getError(int errorCode) override {
			switch (errorCode)
			{
			case 1:
				return noPathError;
			}

			return "";
		}
	};

	class ListCommand : public Command {
	public:
		using Command::Command;
		~ListCommand() = default;

		int startCommand(std::vector<std::string>& arguments) override {
			for (auto& pair : container.getDatas())
			{
				DebugValue(pair.first, pair.second);
			}

			return 0;
		}

		std::string getError(int errorCode) override
		{
			return "";
		}
	};

	class QuitCommand : public Command {
	private:
		bool& running;
	public:
		QuitCommand(Container& container, bool& running) : Command(container), running(running) {
		}
		~QuitCommand() = default;

		int startCommand(std::vector<std::string>& arguments) override {
			running = false;
			return 0;
		}

		std::string getError(int errorCode) override {
			return "";
		}
	};

#pragma endregion






	class CommandsListener {
	private:
		Container& container;

		bool running;
		std::map<std::string, std::unique_ptr<Command>> commands;


		void Loop() {
			auto input = GetInput();
			std::string command;
			std::vector<std::string> attributes;

			if (tryReadInput(input, command, attributes) && commands.contains(command)) {
				std::unique_ptr<Command>& pCommand = commands[command];
				int errorCode = pCommand->startCommand(attributes);
				if(errorCode != 0)
					std::cout << pCommand->getError(errorCode) + '\n';
				std::cout << '\n';
			}
			else {
				std::cout << "There is no command as one you redeemed\n";
			}

			if(running)
				Loop();
		}

		std::string GetInput() {
			std::string input;
			std::cout << "Input your next command: \n";
			std::getline(std::cin, input);
			return input;
		}

		bool tryReadInput(std::string& input, std::string& command, std::vector<std::string>& attributes) {
			auto parts = split(input, ' ');

			for (auto part : parts) {
				if (command == "")
					command = part;
				else {
					attributes.push_back(part);
				}
			}

			return command != "";
		}

	public:
		CommandsListener(Container& container) : container(container) {
			commands.emplace("get", std::make_unique<GetCommand>(container));
			commands.emplace("set", std::make_unique<SetCommand>(container));
			commands.emplace("list", std::make_unique<ListCommand>(container));
			commands.emplace("remove", std::make_unique<RemoveCommand>(container));
			commands.emplace("quit", std::make_unique<QuitCommand>(container, running));

			running = true;
			Loop();
		}
		~CommandsListener() = default;

		void stop() {
			running = false;
		}
	};
}