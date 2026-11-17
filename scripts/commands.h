#pragma once
#include "data.h"
#include <iostream>
#include <string>
#include <sstream>
#include <variant>
#include <map>
#include <vector>

namespace Database {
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

	struct Command {
		virtual int callCommand(std::vector<std::string> params) = 0;
		virtual std::string getError(int errorCode) = 0;
		virtual ~Command() = default;
	};

	struct ListCommand : public Command {
		int callCommand(std::vector<std::string> params) override {
			const auto datas = DataContainer::getInstance()->getDatas();

			for (auto pair : datas)
			{
				DebugValue(pair.first, pair.second);
			}

			return 0;
		}

		std::string getError(int errorCode) override {
			return "";
		}
	};

	struct GetCommand : public Command {
		int callCommand(std::vector<std::string> params) override {
			if (params.size() < 1) return 1;

			std::string key = params[0];

			Value* value = nullptr;
			if (!DataContainer::getInstance()->tryGetValue(key, value))
				return 2;

			if(value != nullptr)
				DebugValue(key, *value);
			return 0;
		}

		std::string getError(int errorCode) override {
			switch (errorCode)
			{
			case 1:
				return "You didnt enter a key";
			case 2:
				return "There isnt saved value with this key in data base";
			}

			return "";
		}
	};

	struct SetCommand : public Command {
		int callCommand(std::vector<std::string> params) override {
			if (params.size() < 2) return 1;

			const auto& key = params[0];
			const auto& text = params[1];

			if (text == "true" || text == "True") {
				writeValue(key, true);
			}
			else if (text == "false" || text == "False") {
				writeValue(key, false);
			}
			else {
				try {
					std::size_t pos = 0;
					int number = std::stoi(text, &pos);

					if (pos == text.size()) {
						writeValue(key, number);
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
						writeValue(key, number);
					}
					else {
						writeValue(key, text);
					}
				}
				catch (const std::exception&) {
					writeValue(key, text);
				}
			}

			return 0;
		}

		template<Savable T>
		void writeValue(const std::string& key, T value) {
			DataContainer::getInstance()->setValue(key, value);
		}

		std::string getError(int errorCode) override {
			switch (errorCode)
			{
			case 1:
				return "You have not entered either a key or a value";
			}

			return "";
		}
	};

	class CommandsListener {
	private:
		std::map<std::string, std::unique_ptr<Command>> commands;

	public:
		CommandsListener() {
			commands.insert_or_assign("list", std::make_unique<ListCommand>());
			commands.insert_or_assign("get", std::make_unique<GetCommand>());
			commands.insert_or_assign("set", std::make_unique<SetCommand>());

			WaitForNextCommand();
		}

		void WaitForNextCommand() {
			std::string input;

			std::cout << "Call a command: ";
			std::getline(std::cin, input);
			std::cout << '\n';

			TryToCallCommand(input);
			WaitForNextCommand();
		}

		void TryToCallCommand(std::string input) {

			std::istringstream stream(input);
			std::vector<std::string> parts;
			std::string part;

			std::string command;

			while (stream >> part) {
				if (command.empty())
					command = part;
				else
					parts.push_back(part);
			}

			if (commands.contains(command))
			{
				CallCommand(commands[command], parts);
			}
			else
			{
				std::cout << "There is no " + command + " command :(\n";
			}
		}

		void CallCommand(const std::unique_ptr<Command>& command, std::vector<std::string> params) {
			int errorCode = command->callCommand(params);
			std::string error = command->getError(errorCode);

			std::cout << error + '\n';
		}

		~CommandsListener() = default;
	};
}