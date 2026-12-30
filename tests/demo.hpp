#pragma once
// Studio build only. Replay uses simulated game inputs and samples the live frame and sound mixer.
// Run in a hidden window, never send keystrokes to other applications or record the desktop.
struct MoviePipe{
 HANDLE sink=nullptr,proc=nullptr;
 vector<unsigned char> data;
 void start(int width,int height,bool workshop=false){
  SECURITY_ATTRIBUTES attr={sizeof(SECURITY_ATTRIBUTES),nullptr,TRUE};
  HANDLE source;
  check(CreatePipe(&source,&sink,&attr,1024*1024)!=0,"Video input");
  SetHandleInformation(sink,HANDLE_FLAG_INHERIT,0);
  HANDLE log=CreateFileW(L"../tests/encode.log",GENERIC_WRITE,FILE_SHARE_READ,&attr,CREATE_ALWAYS,FILE_ATTRIBUTE_NORMAL,nullptr);
  STARTUPINFOW si={};si.cb=sizeof(si);si.dwFlags=STARTF_USESTDHANDLES|STARTF_USESHOWWINDOW;si.wShowWindow=SW_HIDE;
  si.hStdInput=source;si.hStdOutput=si.hStdError=log;
  PROCESS_INFORMATION pi={};
  wchar_t path[MAX_PATH*3]={};
  check(SearchPathW(nullptr,L"ffmpeg.exe",nullptr,MAX_PATH*3,path,nullptr)>0,"FFmpeg required by studio recorder");
  wstring cmd=L"ffmpeg.exe -v error -y -f rawvideo -pix_fmt rgb24 -s "+to_wstring(width)+L"x"+to_wstring(height)+
    L" -framerate 60 -i pipe:0 -an -vf vflip,scale=in_range=full:out_range=tv:out_color_matrix=bt709,format=yuv420p -colorspace bt709 -color_primaries bt709 -color_trc bt709 -c:v libx264 -threads 6 -preset fast -crf 17 -g 120 -pix_fmt yuv420p -movflags +faststart "+(workshop?L"../tests/workshop_video.mp4":L"../tests/demo_video.mp4");
  check(CreateProcessW(path,cmd.data(),nullptr,nullptr,TRUE,CREATE_NO_WINDOW,nullptr,nullptr,&si,&pi)!=0,"launch video encoder");
  CloseHandle(log);CloseHandle(source);CloseHandle(pi.hThread);proc=pi.hProcess;
  data.resize(width*height*3);
 }
 void frame(int w,int h){
  glReadPixels(0,0,w,h,GL_RGB,GL_UNSIGNED_BYTE,data.data());
  size_t k=0;
  while(k<data.size()){
   DWORD n=0;
   check(WriteFile(sink,data.data()+k,static_cast<DWORD>(data.size()-k),&n,nullptr)&&n,"video pipe write");k+=n;
  }
 }
 void close(){
  if(sink){CloseHandle(sink);sink=nullptr;}
  if(proc){
   WaitForSingleObject(proc,INFINITE);DWORD status;GetExitCodeProcess(proc,&status);CloseHandle(proc);proc=nullptr;
   check(status==0,"video encoding error");
  }
 }
};
#include "showcase.inl"
