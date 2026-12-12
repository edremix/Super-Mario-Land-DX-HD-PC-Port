// Test child: records the launch contract without initializing SDL or a GPU.
#include <windows.h>
#include <string>
#include <cstdio>
static std::string utf8(const std::wstring& s){int n=WideCharToMultiByte(CP_UTF8,0,s.data(),(int)s.size(),nullptr,0,nullptr,nullptr);std::string r(n,0);WideCharToMultiByte(CP_UTF8,0,s.data(),(int)s.size(),r.data(),n,nullptr,nullptr);return r;}
static std::wstring env(const wchar_t* name){wchar_t out[32768];DWORD n=GetEnvironmentVariableW(name,out,32768);return n && n<32768 ? std::wstring(out,n) : L"";}
static std::string quote(const std::wstring& s){std::string r="\"";for(char c:utf8(s)){if(c=='\\'||c=='\"')r+='\\';r+=c;}return r+'\"';}
int main(){
 wchar_t cwd[32768];GetCurrentDirectoryW(32768,cwd);
 std::string json="{\"cwd\":"+quote(cwd)+",\"state\":"+quote(env(L"GBRECOMP_STATE_DIR"))+",\"assets\":"+quote(env(L"GBRECOMP_ASSET_DIR"))+",\"rom\":"+quote(env(L"GBRECOMP_ROM_PATH"))+",\"no_launcher\":"+quote(env(L"GBRECOMP_NO_LAUNCHER"))+",\"strict\":"+quote(env(L"GBRECOMP_STRICT_STATIC"))+"}";
 HANDLE file=CreateFileW((env(L"GBRECOMP_STATE_DIR")+L"\\probe.json").c_str(),GENERIC_WRITE,FILE_SHARE_READ,nullptr,CREATE_ALWAYS,0,nullptr);
 if(file==INVALID_HANDLE_VALUE)return 9;DWORD n;WriteFile(file,json.data(),(DWORD)json.size(),&n,nullptr);CloseHandle(file);
 fprintf(stderr,"Launcher child probe completed.\n");
 auto code=env(L"SML_PROBE_EXIT");return code.empty()?0:_wtoi(code.c_str());
}
