#pragma once
#include "base.hpp"
#define glActiveTexture loadedActiveTexture
#define glTexImage3D loadedTexImage3D
#define DEV_GL(X) X(GenVertexArrays,GENVERTEXARRAYS) X(BindVertexArray,BINDVERTEXARRAY) X(GenBuffers,GENBUFFERS) X(BindBuffer,BINDBUFFER) X(BufferData,BUFFERDATA) X(BufferSubData,BUFFERSUBDATA) X(EnableVertexAttribArray,ENABLEVERTEXATTRIBARRAY) X(VertexAttribPointer,VERTEXATTRIBPOINTER) X(VertexAttribDivisor,VERTEXATTRIBDIVISOR) X(UseProgram,USEPROGRAM) X(CreateShader,CREATESHADER) X(ShaderSource,SHADERSOURCE) X(CompileShader,COMPILESHADER) X(GetShaderiv,GETSHADERIV) X(GetShaderInfoLog,GETSHADERINFOLOG) X(CreateProgram,CREATEPROGRAM) X(AttachShader,ATTACHSHADER) X(LinkProgram,LINKPROGRAM) X(DeleteShader,DELETESHADER) X(GetProgramiv,GETPROGRAMIV) X(GetProgramInfoLog,GETPROGRAMINFOLOG) X(GetUniformLocation,GETUNIFORMLOCATION) X(Uniform1f,UNIFORM1F) X(Uniform2f,UNIFORM2F) X(Uniform3f,UNIFORM3F) X(Uniform4f,UNIFORM4F) X(Uniform1i,UNIFORM1I) X(UniformMatrix3fv,UNIFORMMATRIX3FV) X(UniformMatrix4fv,UNIFORMMATRIX4FV) X(ActiveTexture,ACTIVETEXTURE) X(TexImage3D,TEXIMAGE3D) X(GenerateMipmap,GENERATEMIPMAP) X(GenFramebuffers,GENFRAMEBUFFERS) X(BindFramebuffer,BINDFRAMEBUFFER) X(FramebufferTexture2D,FRAMEBUFFERTEXTURE2D) X(CheckFramebufferStatus,CHECKFRAMEBUFFERSTATUS) X(DeleteFramebuffers,DELETEFRAMEBUFFERS) X(DrawElementsInstancedBaseVertex,DRAWELEMENTSINSTANCEDBASEVERTEX) X(DrawElementsBaseVertex,DRAWELEMENTSBASEVERTEX) X(BindAttribLocation,BINDATTRIBLOCATION) X(MultiDrawElementsBaseVertex,MULTIDRAWELEMENTSBASEVERTEX) X(BlendFuncSeparate,BLENDFUNCSEPARATE)
#define WRAP_GL(a,b) static PFNGL##b##PROC gl##a=nullptr;
DEV_GL(WRAP_GL)
#undef WRAP_GL
static GLuint quadVAO=0;
inline void initGL(){
 #define GET_GL(a,b) gl##a=(PFNGL##b##PROC)SDL_GL_GetProcAddress("gl" #a);check(gl##a!=nullptr,"OpenGL unavailable: gl" #a);
 DEV_GL(GET_GL)
 #undef GET_GL
 glGenVertexArrays(1,&quadVAO);glBindVertexArray(quadVAO);
 glPixelStorei(GL_UNPACK_ALIGNMENT,1);glPixelStorei(GL_PACK_ALIGNMENT,1);
 glDisable(GL_DITHER);glDisable(GL_CULL_FACE);glEnable(GL_PROGRAM_POINT_SIZE);glDepthFunc(GL_LEQUAL);
 say((const char*)glGetString(GL_RENDERER));say((const char*)glGetString(GL_VERSION));
}
inline void glCheck(string where){auto err=glGetError();if(err!=GL_NO_ERROR)check(false,where+" GL "+to_string(err));}
static void textReplace(string &s,string a,string b){
 size_t at=0;while((at=s.find(a,at))!=string::npos){s.replace(at,a.size(),b);at+=b.size();}
}
struct Program {
 GLuint id=0;
 unordered_map<string,int> locs;
 static string source(string name,string flags){
  string src=readText("data/shaders/"+name);
  for(string suffix:{"common.glsl","actor.glsl"})if(src.find("#include "+suffix)!=string::npos)textReplace(src,"#include "+suffix,readText("data/shaders/"+suffix));
  src.insert(src.find('\n')+1,flags+"\n");return src;
 }
 static GLuint shader(GLenum type,string name,string flags){
  auto obj=glCreateShader(type);string src=source(name,flags);const char*data=src.c_str();glShaderSource(obj,1,&data,nullptr);glCompileShader(obj);
  GLint success;glGetShaderiv(obj,GL_COMPILE_STATUS,&success);
  if(!success){char log[12000]={};glGetShaderInfoLog(obj,sizeof log,nullptr,log);check(false,name+" "+flags+" "+log);}
  return obj;
 }
 void create(string v,string f,string flags=""){
  id=glCreateProgram();
  GLuint a=shader(GL_VERTEX_SHADER,v,flags),b=shader(GL_FRAGMENT_SHADER,f,flags);
  glAttachShader(id,a);glAttachShader(id,b);
  for(auto p:initializer_list<pair<int,const char*>>{{0,"pos"},{1,"normal"},{2,"data"},{3,"base"},{4,"info"},{3,"row0"},{4,"row1"},{5,"row2"},{6,"rig"},{1,"kind"},{1,"uvIn"},{2,"colorIn"}})glBindAttribLocation(id,p.first,p.second);
  glLinkProgram(id);glDeleteShader(a);glDeleteShader(b);int ok;glGetProgramiv(id,GL_LINK_STATUS,&ok);
  if(!ok){char log[8192]={};glGetProgramInfoLog(id,sizeof log,nullptr,log);check(false,v+" "+f+" "+flags+" "+log);}
 }
 void use(){glUseProgram(id);}
 int at(const char*n){auto q=locs.find(n);if(q!=locs.end())return q->second;return locs[n]=glGetUniformLocation(id,n);}
 void tex(const char*s,int slot){glUniform1i(at(s),slot);}
 void set(const char*s,float f){glUniform1f(at(s),f);}
 void set(const char*s,V p){glUniform3f(at(s),p.x,p.y,p.z);}
 void set(const char*s,P2 p){glUniform2f(at(s),p.x,p.y);}
 void set(const char*s,V4 p){glUniform4f(at(s),p.x,p.y,p.z,p.w);}
 void set(const char*s,const M& m){glUniformMatrix4fv(at(s),1,GL_FALSE,m.a);}
 void ray(const Camera&cam){
  float t=tanf(cam.fov*D2R*.5f);
  V r[3]={cam.right()*t,cam.u()*(t/cam.aspect),cam.fw};
  glUniformMatrix3fv(at("rays"),1,GL_FALSE,(float*)r);
 }
};
static GLuint newBuffer(GLenum dest,size_t bytes,const void*p=nullptr,GLenum mode=GL_STATIC_DRAW){
 GLuint id;glGenBuffers(1,&id);glBindBuffer(dest,id);glBufferData(dest,bytes,p,mode);return id;
}
static GLuint newVAO(){GLuint q;glGenVertexArrays(1,&q);glBindVertexArray(q);return q;}
static void attrib(GLuint loc,int n,int stride,int offset,GLuint divisor=0,GLenum type=GL_FLOAT,bool norm=false){
 glEnableVertexAttribArray(loc);glVertexAttribPointer(loc,n,type,norm?GL_TRUE:GL_FALSE,stride,(const void*)(uintptr_t)offset);glVertexAttribDivisor(loc,divisor);
}
static void fulltri(){glBindVertexArray(quadVAO);glDrawArrays(GL_TRIANGLES,0,3);}
static void btex(int slot,GLuint tex,GLenum target=GL_TEXTURE_2D){
 glActiveTexture(GL_TEXTURE0+slot);glBindTexture(target,tex);
}
static void filtering(GLenum target,bool clampBorder,bool mip,bool nearest=false){
 auto filter=nearest?GL_NEAREST:GL_LINEAR;
 glTexParameteri(target,GL_TEXTURE_WRAP_S,clampBorder?GL_CLAMP_TO_EDGE:GL_REPEAT);
 glTexParameteri(target,GL_TEXTURE_WRAP_T,clampBorder?GL_CLAMP_TO_EDGE:GL_REPEAT);
 glTexParameteri(target,GL_TEXTURE_MIN_FILTER,mip?GL_LINEAR_MIPMAP_LINEAR:filter);
 glTexParameteri(target,GL_TEXTURE_MAG_FILTER,filter);
 if(mip)glGenerateMipmap(target);
}
static GLuint texture2D(int w,int h,GLint internal,GLenum fmt,GLenum type,const void*data,bool mips=false,bool border=true,bool nearest=false){
 GLuint id;glGenTextures(1,&id);btex(0,id);
 glTexImage2D(GL_TEXTURE_2D,0,internal,w,h,0,fmt,type,data);filtering(GL_TEXTURE_2D,border,mips,nearest);return id;
}
static GLuint imageTex(const string&path,bool single=false,bool mip=true){
 int w,h,n;auto p=stbi_load(path.c_str(),&w,&h,&n,single?1:4);check(p!=nullptr,"Missing texture "+path);
 auto id=texture2D(w,h,single?GL_R8:GL_RGBA8,single?GL_RED:GL_RGBA,GL_UNSIGNED_BYTE,p,mip,true);
 stbi_image_free(p);return id;
}
static GLuint textureStack(int w,int h,int depth,bool mono,const void*p){
 GLuint id;glGenTextures(1,&id);btex(0,id,GL_TEXTURE_2D_ARRAY);
 glTexImage3D(GL_TEXTURE_2D_ARRAY,0,mono?GL_R8:GL_RGBA8,w,h,depth,0,mono?GL_RED:GL_RGBA,GL_UNSIGNED_BYTE,p);
 filtering(GL_TEXTURE_2D_ARRAY,false,true);
 if(mono){
  GLint sw[4]={GL_RED,GL_RED,GL_RED,GL_ONE};glTexParameteriv(GL_TEXTURE_2D_ARRAY,GL_TEXTURE_SWIZZLE_RGBA,sw);
  if(SDL_GL_ExtensionSupported("GL_EXT_texture_filter_anisotropic"))glTexParameterf(GL_TEXTURE_2D_ARRAY,GL_TEXTURE_MAX_ANISOTROPY_EXT,4);
 }
 return id;
}
struct Frame{
 int w=0,h=0;GLuint fb=0,col=0,depth=0;
 void fit(int x,int y,bool isDepth=false,bool mip=false){
  if(w==x&&h==y&&fb)return;
  if(fb)glDeleteFramebuffers(1,&fb);if(col)glDeleteTextures(1,&col);if(depth)glDeleteTextures(1,&depth);col=depth=fb=0;
  w=x;h=y;
  glGenFramebuffers(1,&fb);glBindFramebuffer(GL_FRAMEBUFFER,fb);
  if(!isDepth){
   col=texture2D(w,h,GL_RGBA16F,GL_RGBA,GL_FLOAT,nullptr,mip,true);glFramebufferTexture2D(GL_FRAMEBUFFER,GL_COLOR_ATTACHMENT0,GL_TEXTURE_2D,col,0);
  }else{glDrawBuffer(GL_NONE);glReadBuffer(GL_NONE);}
  depth=texture2D(w,h,GL_DEPTH_COMPONENT24,GL_DEPTH_COMPONENT,GL_UNSIGNED_INT,nullptr,false,true,!isDepth);
  if(isDepth){
   glTexParameteri(GL_TEXTURE_2D,GL_TEXTURE_COMPARE_MODE,GL_COMPARE_REF_TO_TEXTURE);glTexParameteri(GL_TEXTURE_2D,GL_TEXTURE_COMPARE_FUNC,GL_LEQUAL);
  }
  glFramebufferTexture2D(GL_FRAMEBUFFER,GL_DEPTH_ATTACHMENT,GL_TEXTURE_2D,depth,0);
  check(glCheckFramebufferStatus(GL_FRAMEBUFFER)==GL_FRAMEBUFFER_COMPLETE,"Render target allocation failed");
  glBindFramebuffer(GL_FRAMEBUFFER,0);
 }
 void bind(){glBindFramebuffer(GL_FRAMEBUFFER,fb);glViewport(0,0,w,h);}
};
static vector<uint8_t> pixels(int w,int h){
 vector<uint8_t> p(w*h*3);glReadPixels(0,0,w,h,GL_RGB,GL_UNSIGNED_BYTE,p.data());
 for(int y=0;y<h/2;y++)swap_ranges(p.begin()+3*w*y,p.begin()+3*w*(y+1),p.begin()+3*w*(h-y-1));return p;
}
static bool capture(const string&name,int w,int h){
 auto v=pixels(w,h);
 if(name.size()>4&&name.substr(name.size()-4)==".jpg")return stbi_write_jpg(name.c_str(),w,h,3,v.data(),95);
 return stbi_write_png(name.c_str(),w,h,3,v.data(),w*3);
}
