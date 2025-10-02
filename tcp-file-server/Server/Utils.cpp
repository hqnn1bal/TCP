#include<string>
#include<vector>
#include<fstream>
#include"Utils.h"

	bool FileUtils::file_exists(const std::string& filename)
	{
		std::ifstream file(filename);
		return file.good();
	}

	std::vector<char> FileUtils::file_read(const std::string& filename)
	{
		std::ifstream file(filename, std::ios::binary);
		return { std::istreambuf_iterator<char>(file), {} };
	}

	void FileUtils::file_write(const std::string& filename, const std::vector<char>& data)
	{
		std::ofstream file(filename, std::ios::binary);
		file.write(data.data(), data.size());
	}
