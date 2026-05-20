// / / / / / / / / / / / / / / / / / / / / / / / / / / / / / / / / / / / / / / 
// Program:  PlantUML-Generation Plugin
// File:     Platform-specific ClangTool invocation adjustments
// Date:     20 May 2026
// Author:   J. S. Lindberg
//
// Copyright (C) 2026 Jon S. Lindberg
//
// This file is part of cppuml.
//
// cppuml is free software: you can redistribute it and/or modify it under the
// terms of the GNU Lesser General Public License as published by the Free
// Software Foundation, either version 3 of the License, or (at your option)
// any later version.
//
// cppuml is distributed in the hope that it will be useful, but WITHOUT ANY
// WARRANTY; without even the implied warranty of MERCHANTABILITY or FITNESS FOR
// A PARTICULAR PURPOSE. See the GNU Lesser General Public License for more
// details.
//
// You should have received a copy of the GNU Lesser General Public License
// along with cppuml. If not, see <https://www.gnu.org/licenses/>.
//
// / / / / / / / / / / / / / / / / / / / / / / / / / / / / / / / / / / / / / / 

#include "ToolingInvocation.h"

#include <clang/Tooling/ArgumentsAdjusters.h>

#include <array>
#include <cctype>
#include <cstdio>
#include <memory>
#include <string>

namespace
{
	std::string trimTrailingWhitespace(std::string value)
	{
		while (!value.empty() && std::isspace(static_cast<unsigned char>(value.back())))
			value.pop_back();

		return value;
	}

	std::string getMacOSSDKPath()
	{
		std::array<char, 512>	buffer{};
		std::string		output;
		std::unique_ptr<FILE, decltype(&pclose)>
					pipe(popen("xcrun --show-sdk-path 2>/dev/null", "r"), &pclose);

		if (!pipe)
			return std::string();

		while (fgets(buffer.data(), static_cast<int>(buffer.size()), pipe.get()) != nullptr)
			output += buffer.data();

		return trimTrailingWhitespace(output);
	}

	std::string runCompilerQuery(const std::string & compilerPath, const char * query)
	{
		std::array<char, 512>	buffer{};
		std::string		output;
		std::string		command(compilerPath + " " + query + " 2>/dev/null");
		std::unique_ptr<FILE, decltype(&pclose)>
					pipe(popen(command.c_str(), "r"), &pclose);

		if (!pipe)
			return std::string();

		while (fgets(buffer.data(), static_cast<int>(buffer.size()), pipe.get()) != nullptr)
			output += buffer.data();

		return trimTrailingWhitespace(output);
	}
}

void configureToolInvocationForPlatform(clang::tooling::ClangTool & tool)
{
#if defined(__APPLE__)
	const std::string	sdkPath(getMacOSSDKPath());

	if (sdkPath.empty())
		return;

	tool.appendArgumentsAdjuster(
	  [ sdkPath ] (const clang::tooling::CommandLineArguments & args, llvm::StringRef)
	  {
		bool		hasSysroot(false);
		bool		hasResourceDir(false);
		std::string	resourceDir;

		for (std::size_t idx = 0; idx < args.size(); ++idx)
		{
			if (args[idx] == "-isysroot" || args[idx].starts_with("-isysroot") ||
			  args[idx].starts_with("--sysroot"))
				hasSysroot = true;
			else if (args[idx] == "-resource-dir" || args[idx].starts_with("-resource-dir"))
				hasResourceDir = true;
		}

		if (!hasResourceDir && !args.empty())
			resourceDir = runCompilerQuery(args[0], "-print-resource-dir");

		if (hasSysroot && (hasResourceDir || resourceDir.empty()))
			return args;

		clang::tooling::CommandLineArguments adjusted;

		if (!args.empty())
			adjusted.push_back(args[0]);

		if (!hasSysroot)
		{
			adjusted.push_back("-isysroot");
			adjusted.push_back(sdkPath);
		}

		if (!hasResourceDir && !resourceDir.empty())
		{
			adjusted.push_back("-resource-dir");
			adjusted.push_back(resourceDir);
		}

		for (std::size_t idx = 1; idx < args.size(); ++idx)
			adjusted.push_back(args[idx]);

		return adjusted;
	  });
#else
	(void)tool;
#endif
}
