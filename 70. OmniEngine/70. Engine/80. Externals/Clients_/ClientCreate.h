/* PRAGAMS */
#pragma once


/* INCLUDES */
#include <Windows.h>
#include <ShObjIdl.h>

#include <filesystem>
#include <fstream>
#include <string>


/* Namespace */
namespace fs = std::filesystem;


// inline std::string CreateProject()
// {
//     CoInitializeEx(
//         nullptr,
//         COINIT_APARTMENTTHREADED
//     );
// 
// 
//     /*
//         Dialog
//     */
// 
//     IFileSaveDialog* dialog = nullptr;
// 
//     HRESULT result = CoCreateInstance(
//         CLSID_FileSaveDialog,
//         nullptr,
//         CLSCTX_INPROC_SERVER,
//         IID_PPV_ARGS(&dialog)
//     );
// 
//     if (FAILED(result))
//         return {};
// 
// 
//     /*
//         Options
//     */
// 
//     DWORD options = 0;
// 
//     dialog->GetOptions(&options);
// 
//     dialog->SetOptions(
//         options |
//         FOS_FORCEFILESYSTEM |
//         FOS_NOREADONLYRETURN
//     );
// 
//     dialog->SetFileName(L"MyGame");
// 
// 
//     /*
//         Show
//     */
// 
//     result = dialog->Show(nullptr);
// 
//     if (FAILED(result))
//     {
//         dialog->Release();
//         return {};
//     }
// 
// 
//     /*
//         Path
//     */
// 
//     IShellItem* item = nullptr;
// 
//     result = dialog->GetResult(&item);
// 
//     if (FAILED(result))
//     {
//         dialog->Release();
//         return {};
//     }
// 
// 
//     PWSTR path = nullptr;
// 
//     result = item->GetDisplayName(
//         SIGDN_FILESYSPATH,
//         &path
//     );
// 
//     if (FAILED(result))
//     {
//         item->Release();
//         dialog->Release();
//         return {};
//     }
// 
// 
//     fs::path projectPath(path);
// 
//     CoTaskMemFree(path);
// 
//     item->Release();
//     dialog->Release();
// 
// 
//     /*
//         Project Name
//     */
// 
//     const std::wstring projectName =
//         projectPath.filename().wstring();
// 
// 
//     /*
//         Already Exists
//     */
// 
//     if (fs::is_directory(projectPath))
//     {
//         return std::string(
//             projectName.begin(),
//             projectName.end()
//         );
//     }
// 
// 
//     /*
//         Create Project
//     */
// 
//     try
//     {
//         fs::create_directories(
//             projectPath / L"Assets"
//         );
// 
//         fs::create_directories(
//             projectPath
//             / projectName
//             / L"Sources"
//         );
// 
// 
//         /*
//             Solution
//         */
// 
//         std::ofstream solutionFile(
//             projectPath
//             / (projectName + L".sln")
//         );
// 
// 
//         /*
//             Project
//         */
// 
//         std::ofstream projectFile(
//             projectPath
//             / projectName
//             / (projectName + L".vcxproj")
//         );
// 
// 
//         /*
//             Source
//         */
// 
//         std::ofstream sourceFile(
//             projectPath
//             / projectName
//             / L"Sources"
//             / (projectName + L".cpp")
//         );
// 
// 
//         if (!solutionFile ||
//             !projectFile ||
//             !sourceFile)
//         {
//             return {};
//         }
// 
// 
//         /*
//             Source Content
//         */
// 
//         sourceFile <<
//             "#include <iostream>\n\n"
//             "int main()\n"
//             "{\n"
//             "    return 0;\n"
//             "}\n";
// 
// 
//         /*
//             Return
//         */
// 
//         return std::string(
//             projectName.begin(),
//             projectName.end()
//         );
//     }
//     catch (...)
//     {
//         return {};
//     }
// }