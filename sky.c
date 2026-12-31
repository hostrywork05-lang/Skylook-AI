#define UNICODE
#define _UNICODE
#include <windows.h>
#include <shellapi.h>
#include <shlobj.h>
#include <wchar.h>
#include <stdio.h>
#include <wctype.h>
#define EVENT (WM_APP+4)
static NOTIFYICONDATA ni;
static HINSTANCE inst;
static int enabled,editing;
static UINT restart;
static WCHAR root[MAX_PATH],file[MAX_PATH],python[MAX_PATH];
static const WCHAR *options[]={L"Calculator",L"Notepad",L"Web search",L"Email draft",L"Save a note",L"Desktop AI - preview",L"Desktop AI - live"};
static void msg(HWND w,LPCWSTR t){MessageBox(w,t,L"Skylook",MB_OK|MB_ICONINFORMATION);}
static int ask(HWND w,LPCWSTR t){return MessageBox(w,t,L"Skylook",MB_YESNO|MB_DEFBUTTON2|MB_ICONQUESTION)==IDYES;}
static void openItem(HWND w,LPCWSTR s){
 if((INT_PTR)ShellExecute(w,L"open",s,NULL,NULL,SW_SHOW)<=32)msg(w,L"Could not open this item. Check your default applications.");
}
static int guess(WCHAR *s){
 WCHAR t[501];lstrcpyn(t,s,501);CharLowerBuff(t,wcslen(t));
 for(int i=0;t[i];i++)if(t[i]=='='||t[i]=='['||t[i]==']'||t[i]==';')return 2;
 int saved=GetPrivateProfileInt(L"phrases",t,0,file);
 if(saved>=1&&saved<=5)return saved-1;
 if(wcsstr(t,L"calc")||wcsstr(t,L"कैलकुलेटर"))return 0;
 if(wcsstr(t,L"notepad")||wcsstr(t,L"नोटपैड"))return 1;
 if(wcsstr(t,L"mail")||wcsstr(t,L"मेल"))return 3;
 if(wcsstr(t,L"note")||wcsstr(t,L"नोट"))return 4;
 return 2;
}
static void run(HWND w,int a,WCHAR *t){
 WCHAR buf[8192]; char text[2048];
 int n=WideCharToMultiByte(CP_UTF8,0,t,-1,text,sizeof text,NULL,NULL);
 if(!n)return;
 if(a<2){GetSystemDirectory(buf,MAX_PATH);lstrcat(buf,a?L"\\notepad.exe":L"\\calc.exe");openItem(w,buf);}
 else if(a==2||a==3){
 lstrcpy(buf,a==2?L"https://www.google.com/search?q=":L"mailto:?body=");
 WCHAR *p=buf+wcslen(buf);
 for(int i=0;i<n-1;i++){swprintf(p,4,L"%%%02X",(unsigned char)text[i]);p+=3;}
 openItem(w,buf);
 }else if(a==4){
 swprintf(buf,8192,L"%ls\\Notes.txt",root);
 FILE *f=_wfopen(buf,L"ab");if(!f){msg(w,L"Cannot save note.");return;}
 int ok=fprintf(f,"%s\r\n",text)>0;
 if(fclose(f)||!ok)msg(w,L"Write failed.");else msg(w,L"Saved. Choose Open folder to read Notes.txt.");
 }else{
 if(GetFileAttributes(python)==INVALID_FILE_ATTRIBUTES){msg(w,L"Optional AI engine not installed. See the source package guide.");return;}
 if(wcschr(t,L'"')||t[wcslen(t)-1]=='\\'){msg(w,L"Remove double quotes or ending backslash.");return;}
 if(!ask(w,a==6?L"LIVE may share your screen and control your PC. Continue?":L"Preview may share your screen with your model provider. Continue?"))return;
 swprintf(buf,8192,L"\"%ls\" -m freefall run %ls \"--text=%ls\"",python,a==6?L"--live":L"--dry-run",t);
 STARTUPINFO si={sizeof(si)};PROCESS_INFORMATION pi={0};
 if(CreateProcess(python,buf,NULL,NULL,FALSE,CREATE_NEW_CONSOLE,NULL,root,&si,&pi)){CloseHandle(pi.hThread);CloseHandle(pi.hProcess);}
 else msg(w,L"Failed to start the optional AI engine.");
 }
}
static INT_PTR CALLBACK prompt(HWND d,UINT m,WPARAM wp,LPARAM lp){
 WCHAR t[501];
 if(m==WM_INITDIALOG){
 for(int i=0;i<7;i++)SendDlgItemMessage(d,11,CB_ADDSTRING,0,(LPARAM)options[i]);
 SendDlgItemMessage(d,10,EM_SETLIMITTEXT,500,0);
 SendDlgItemMessage(d,11,CB_SETCURSEL,2,0);return TRUE;}
 if(m==WM_COMMAND){
 GetDlgItemText(d,10,t,501);
 if(LOWORD(wp)==10&&HIWORD(wp)==EN_CHANGE)SendDlgItemMessage(d,11,CB_SETCURSEL,guess(t),0);
 if(LOWORD(wp)==IDCANCEL){EndDialog(d,0);return TRUE;}
 if(LOWORD(wp)==IDOK){
 int a=SendDlgItemMessage(d,11,CB_GETCURSEL,0,0);
 if(!*t&&a>1){msg(d,L"Enter a request first.");return TRUE;}
 if(IsDlgButtonChecked(d,12)){
 if(!*t||a>4||wcspbrk(t,L"=[];")){msg(d,L"Use a simple phrase for basic actions only, or untick Remember.");return TRUE;}
 WCHAR val[2]={L'1'+a,0};
 if(!WritePrivateProfileString(L"phrases",t,val,file))msg(d,L"Could not remember this choice.");
 }
 run(d,a,t);EndDialog(d,1);return TRUE;}}
 return FALSE;
}
static void toggle(HWND w){
 if(enabled){UnregisterHotKey(w,1);enabled=0;}
 else {enabled=1;if(!RegisterHotKey(w,1,MOD_CONTROL|MOD_ALT|MOD_NOREPEAT,VK_SPACE))msg(w,L"Shortcut busy. Click the tray icon instead.");}
 lstrcpy(ni.szTip,enabled?L"Skylook ON - click to ask":L"Skylook OFF - click to enable");
 Shell_NotifyIcon(NIM_MODIFY,&ni);
 if(enabled)msg(w,L"Skylook enabled. Click the icon or press Ctrl + Alt + Space. Right-click for settings.");
}
static LRESULT CALLBACK proc(HWND w,UINT m,WPARAM wp,LPARAM lp){
 if(restart&&m==restart)Shell_NotifyIcon(NIM_ADD,&ni);
 if(m==EVENT&&lp==WM_RBUTTONUP&&!editing){
 POINT p;GetCursorPos(&p);HMENU h=CreatePopupMenu();
 AppendMenu(h,0,1,enabled?L"Disable Skylook":L"Enable Skylook");
 AppendMenu(h,0,2,L"Open folder");AppendMenu(h,0,3,L"Exit Skylook");
 SetForegroundWindow(w);int id=TrackPopupMenu(h,TPM_RETURNCMD,p.x,p.y,0,w,NULL);DestroyMenu(h);
 if(id==1)toggle(w);if(id==2)openItem(w,root);if(id==3)DestroyWindow(w);return 0;}
 if((m==WM_HOTKEY||(m==EVENT&&lp==WM_LBUTTONUP))&&!editing){
 editing=1;if(!enabled)toggle(w);else DialogBox(inst,MAKEINTRESOURCE(100),w,prompt);editing=0;return 0;}
 if(m==WM_DESTROY){UnregisterHotKey(w,1);Shell_NotifyIcon(NIM_DELETE,&ni);PostQuitMessage(0);return 0;}
 return DefWindowProc(w,m,wp,lp);
}
int WINAPI WinMain(HINSTANCE h,HINSTANCE prev,LPSTR args,int show){
 WCHAR dst[MAX_PATH],src[MAX_PATH];inst=h;SetProcessDPIAware();
 if(SHGetFolderPath(NULL,CSIDL_PROGRAMS,NULL,0,dst)||SHGetFolderPath(NULL,CSIDL_LOCAL_APPDATA,NULL,0,root)||wcslen(dst)>235||wcslen(root)>205)return 1;
 lstrcat(dst,L"\\Skylook.exe");GetModuleFileName(NULL,src,MAX_PATH);
 if(lstrcmpi(dst,src)){
 if(ask(NULL,L"Install Skylook for this Windows user in the Start menu? No automatic startup.")){
 if(!CopyFile(src,dst,TRUE))msg(NULL,L"Could not install. Check if Skylook already exists in Start.");
 else {msg(NULL,L"Installed. Click Skylook in Start to enable it.");}}
 return 0;}
 HWND old=FindWindow(L"SkylookTray2026",NULL);
 if(old){PostMessage(old,EVENT,1,WM_LBUTTONUP);return 0;}
 lstrcat(root,L"\\Skylook");CreateDirectory(root,NULL);
 swprintf(file,MAX_PATH,L"%ls\\Choices.ini",root);
 swprintf(python,MAX_PATH,L"%ls\\engine\\Scripts\\python.exe",root);
 HANDLE f=CreateFile(file,GENERIC_WRITE,0,NULL,CREATE_NEW,FILE_ATTRIBUTE_NORMAL,NULL);
 if(f!=INVALID_HANDLE_VALUE){DWORD out;WriteFile(f,"\xff\xfe",2,&out,NULL);CloseHandle(f);}
 WNDCLASS wc={0};wc.hInstance=h;wc.lpfnWndProc=proc;wc.lpszClassName=L"SkylookTray2026";
 RegisterClass(&wc);HWND w=CreateWindow(wc.lpszClassName,L"Skylook",0,0,0,0,0,NULL,NULL,h,NULL);
 restart=RegisterWindowMessage(L"TaskbarCreated");
 ni.cbSize=sizeof ni;ni.hWnd=w;ni.uID=1;ni.uFlags=NIF_ICON|NIF_MESSAGE|NIF_TIP;ni.uCallbackMessage=EVENT;ni.hIcon=LoadIcon(h,MAKEINTRESOURCE(1));
 if(!w||!Shell_NotifyIcon(NIM_ADD,&ni)){msg(NULL,L"Could not create tray icon.");return 1;}
 toggle(w);MSG m;while(GetMessage(&m,NULL,0,0)>0){TranslateMessage(&m);DispatchMessage(&m);}return 0;
}
