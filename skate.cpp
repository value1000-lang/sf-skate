// ============================================================================
//  SF STREET SESSION '26  —  a single-file 3D street skateboarding game
//  C++17 + SDL2 + OpenGL 3.3 core.  Every mesh, texture, animation, shader and
//  sound effect is generated procedurally in code.  Zero external asset files.
//
//  Windows (MinGW-w64, PowerShell):
//    g++ -O2 -std=c++17 skate.cpp -I"<SDL2_DIR>\include" -L"<SDL2_DIR>\lib" -o skate.exe -lmingw32 -lSDL2main -lSDL2 -lopengl32
//    (put SDL2.dll next to skate.exe, then:  .\skate.exe )
//  Linux:
//    g++ -O2 -std=c++17 skate.cpp -o skate $(sdl2-config --cflags --libs) -lGL
//  macOS:
//    clang++ -O2 -std=c++17 skate.cpp -o skate $(sdl2-config --cflags --libs) -framework OpenGL
// ============================================================================
#if defined(__has_include)
#  if __has_include(<SDL2/SDL.h>)
#    include <SDL2/SDL.h>
#  else
#    include <SDL.h>
#  endif
#else
#  include <SDL.h>
#endif

#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <cmath>
#include <cstdint>
#include <cstddef>
#include <vector>
#include <string>
#include <algorithm>
#include <array>
#include <atomic>
#include <memory>
#include <functional>
#include <ctime>

// ---------------------------------------------------------------------------
//  Minimal OpenGL loader (no GLEW / GLAD): types, enums, SDL_GL_GetProcAddress
// ---------------------------------------------------------------------------
#ifdef _WIN32
#  define GLCALL __stdcall
#else
#  define GLCALL
#endif
typedef unsigned int GLenum;   typedef unsigned int GLuint;   typedef int GLint;
typedef int GLsizei;           typedef float GLfloat;         typedef unsigned char GLboolean;
typedef unsigned int GLbitfield; typedef char GLchar;         typedef ptrdiff_t GLsizeiptr;
typedef ptrdiff_t GLintptr;    typedef unsigned char GLubyte;

#define GL_COLOR_BUFFER_BIT 0x4000
#define GL_DEPTH_BUFFER_BIT 0x0100
#define GL_DEPTH_TEST 0x0B71
#define GL_BLEND 0x0BE2
#define GL_CULL_FACE 0x0B44
#define GL_SRC_ALPHA 0x0302
#define GL_ONE_MINUS_SRC_ALPHA 0x0303
#define GL_ONE 1
#define GL_ZERO 0
#define GL_TRIANGLES 0x0004
#define GL_FLOAT 0x1406
#define GL_UNSIGNED_BYTE 0x1401
#define GL_ARRAY_BUFFER 0x8892
#define GL_STATIC_DRAW 0x88E4
#define GL_DYNAMIC_DRAW 0x88E8
#define GL_STREAM_DRAW 0x88E0
#define GL_VERTEX_SHADER 0x8B31
#define GL_FRAGMENT_SHADER 0x8B30
#define GL_COMPILE_STATUS 0x8B81
#define GL_LINK_STATUS 0x8B82
#define GL_TEXTURE_2D 0x0DE1
#define GL_TEXTURE0 0x84C0
#define GL_TEXTURE1 0x84C1
#define GL_TEXTURE2 0x84C2
#define GL_TEXTURE_MIN_FILTER 0x2801
#define GL_TEXTURE_MAG_FILTER 0x2800
#define GL_TEXTURE_WRAP_S 0x2802
#define GL_TEXTURE_WRAP_T 0x2803
#define GL_LINEAR 0x2601
#define GL_NEAREST 0x2600
#define GL_LINEAR_MIPMAP_LINEAR 0x2703
#define GL_REPEAT 0x2901
#define GL_CLAMP_TO_EDGE 0x812F
#define GL_RGBA 0x1908
#define GL_RGBA8 0x8058
#define GL_DEPTH_COMPONENT 0x1902
#define GL_DEPTH_COMPONENT24 0x81A6
#define GL_FRAMEBUFFER 0x8D40
#define GL_READ_FRAMEBUFFER 0x8CA8
#define GL_DRAW_FRAMEBUFFER 0x8CA9
#define GL_COLOR_ATTACHMENT0 0x8CE0
#define GL_DEPTH_ATTACHMENT 0x8D00
#define GL_RENDERBUFFER 0x8D41
#define GL_FRAMEBUFFER_COMPLETE 0x8CD5
#define GL_LESS 0x0201
#define GL_LEQUAL 0x0203
#define GL_TEXTURE_COMPARE_MODE 0x884C
#define GL_TEXTURE_COMPARE_FUNC 0x884D
#define GL_COMPARE_REF_TO_TEXTURE 0x884E
#define GL_POLYGON_OFFSET_FILL 0x8037
#define GL_CLIP_DISTANCE0 0x3000
#define GL_VERSION 0x1F02
#define GL_RENDERER 0x1F01
#define GL_TEXTURE_MAX_ANISOTROPY 0x84FE
#define GL_FALSE 0
#define GL_TRUE 1

#define GL_FUNCS(X) \
X(void, glClear, (GLbitfield)) \
X(void, glClearColor, (GLfloat, GLfloat, GLfloat, GLfloat)) \
X(void, glEnable, (GLenum)) \
X(void, glDisable, (GLenum)) \
X(void, glViewport, (GLint, GLint, GLsizei, GLsizei)) \
X(void, glBlendFunc, (GLenum, GLenum)) \
X(void, glDepthMask, (GLboolean)) \
X(void, glDepthFunc, (GLenum)) \
X(GLenum, glGetError, (void)) \
X(const GLubyte*, glGetString, (GLenum)) \
X(void, glPolygonOffset, (GLfloat, GLfloat)) \
X(void, glDrawArrays, (GLenum, GLint, GLsizei)) \
X(void, glGenTextures, (GLsizei, GLuint*)) \
X(void, glDeleteTextures, (GLsizei, const GLuint*)) \
X(void, glBindTexture, (GLenum, GLuint)) \
X(void, glTexImage2D, (GLenum, GLint, GLint, GLsizei, GLsizei, GLint, GLenum, GLenum, const void*)) \
X(void, glTexParameteri, (GLenum, GLenum, GLint)) \
X(void, glTexParameterf, (GLenum, GLenum, GLfloat)) \
X(void, glActiveTexture, (GLenum)) \
X(void, glGenerateMipmap, (GLenum)) \
X(void, glGenBuffers, (GLsizei, GLuint*)) \
X(void, glBindBuffer, (GLenum, GLuint)) \
X(void, glBufferData, (GLenum, GLsizeiptr, const void*, GLenum)) \
X(void, glGenVertexArrays, (GLsizei, GLuint*)) \
X(void, glBindVertexArray, (GLuint)) \
X(void, glEnableVertexAttribArray, (GLuint)) \
X(void, glVertexAttribPointer, (GLuint, GLint, GLenum, GLboolean, GLsizei, const void*)) \
X(GLuint, glCreateShader, (GLenum)) \
X(void, glShaderSource, (GLuint, GLsizei, const GLchar* const*, const GLint*)) \
X(void, glCompileShader, (GLuint)) \
X(void, glGetShaderiv, (GLuint, GLenum, GLint*)) \
X(void, glGetShaderInfoLog, (GLuint, GLsizei, GLsizei*, GLchar*)) \
X(void, glDeleteShader, (GLuint)) \
X(GLuint, glCreateProgram, (void)) \
X(void, glAttachShader, (GLuint, GLuint)) \
X(void, glBindAttribLocation, (GLuint, GLuint, const GLchar*)) \
X(void, glLinkProgram, (GLuint)) \
X(void, glGetProgramiv, (GLuint, GLenum, GLint*)) \
X(void, glGetProgramInfoLog, (GLuint, GLsizei, GLsizei*, GLchar*)) \
X(void, glUseProgram, (GLuint)) \
X(GLint, glGetUniformLocation, (GLuint, const GLchar*)) \
X(void, glUniform1i, (GLint, GLint)) \
X(void, glUniform1f, (GLint, GLfloat)) \
X(void, glUniform2f, (GLint, GLfloat, GLfloat)) \
X(void, glUniform3f, (GLint, GLfloat, GLfloat, GLfloat)) \
X(void, glUniform4f, (GLint, GLfloat, GLfloat, GLfloat, GLfloat)) \
X(void, glUniformMatrix4fv, (GLint, GLsizei, GLboolean, const GLfloat*)) \
X(void, glGenFramebuffers, (GLsizei, GLuint*)) \
X(void, glDeleteFramebuffers, (GLsizei, const GLuint*)) \
X(void, glBindFramebuffer, (GLenum, GLuint)) \
X(void, glFramebufferTexture2D, (GLenum, GLenum, GLenum, GLuint, GLint)) \
X(GLenum, glCheckFramebufferStatus, (GLenum)) \
X(void, glGenRenderbuffers, (GLsizei, GLuint*)) \
X(void, glDeleteRenderbuffers, (GLsizei, const GLuint*)) \
X(void, glBindRenderbuffer, (GLenum, GLuint)) \
X(void, glRenderbufferStorage, (GLenum, GLenum, GLsizei, GLsizei)) \
X(void, glRenderbufferStorageMultisample, (GLenum, GLsizei, GLenum, GLsizei, GLsizei)) \
X(void, glFramebufferRenderbuffer, (GLenum, GLenum, GLenum, GLuint)) \
X(void, glBlitFramebuffer, (GLint, GLint, GLint, GLint, GLint, GLint, GLint, GLint, GLbitfield, GLenum)) \
X(void, glDrawBuffer, (GLenum)) \
X(void, glReadBuffer, (GLenum)) \
X(void, glReadPixels, (GLint, GLint, GLsizei, GLsizei, GLenum, GLenum, void*))

#define GL_DECLARE(ret, name, args) typedef ret (GLCALL *PFN_##name) args; static PFN_##name name = nullptr;
GL_FUNCS(GL_DECLARE)

static bool loadGL() {
    bool ok = true;
#define GL_LOAD(ret, name, args) \
    name = (PFN_##name)SDL_GL_GetProcAddress(#name); \
    if (!name) { fprintf(stderr, "Missing GL function: %s\n", #name); ok = false; }
    GL_FUNCS(GL_LOAD)
    return ok;
}

// ---------------------------------------------------------------------------
//  Math
// ---------------------------------------------------------------------------
static const float PI = 3.14159265358979f;
static const float TAU = 6.28318530717959f;
static inline float clampf(float v, float a, float b) { return v < a ? a : (v > b ? b : v); }
static inline float lerpf(float a, float b, float t) { return a + (b - a) * t; }
static inline float sat(float v) { return clampf(v, 0.f, 1.f); }
static inline float smooth01(float t) { t = sat(t); return t * t * (3.f - 2.f * t); }
static inline float smoothstepf(float a, float b, float x) { return smooth01((x - a) / (b - a)); }
static inline float wrapAngle(float a) { while (a > PI) a -= TAU; while (a < -PI) a += TAU; return a; }
static inline float signf(float v) { return v < 0.f ? -1.f : 1.f; }
static inline float approach(float v, float target, float rate, float dt) { return v + (target - v) * (1.f - std::exp(-rate * dt)); }

struct V2 { float x = 0, y = 0; V2() {} V2(float a, float b) : x(a), y(b) {} };
struct V3 {
    float x = 0, y = 0, z = 0;
    V3() {}
    V3(float a, float b, float c) : x(a), y(b), z(c) {}
    V3 operator+(const V3& o) const { return V3(x + o.x, y + o.y, z + o.z); }
    V3 operator-(const V3& o) const { return V3(x - o.x, y - o.y, z - o.z); }
    V3 operator*(float s) const { return V3(x * s, y * s, z * s); }
    V3 operator/(float s) const { return V3(x / s, y / s, z / s); }
    V3 operator-() const { return V3(-x, -y, -z); }
    V3& operator+=(const V3& o) { x += o.x; y += o.y; z += o.z; return *this; }
    V3& operator-=(const V3& o) { x -= o.x; y -= o.y; z -= o.z; return *this; }
    V3& operator*=(float s) { x *= s; y *= s; z *= s; return *this; }
};
static inline V3 operator*(float s, const V3& v) { return v * s; }
static inline float dot(const V3& a, const V3& b) { return a.x * b.x + a.y * b.y + a.z * b.z; }
static inline V3 cross(const V3& a, const V3& b) { return V3(a.y * b.z - a.z * b.y, a.z * b.x - a.x * b.z, a.x * b.y - a.y * b.x); }
static inline float len(const V3& a) { return std::sqrt(dot(a, a)); }
static inline float len2(const V3& a) { return dot(a, a); }
static inline V3 norm(const V3& a) { float l = len(a); return l > 1e-8f ? a / l : V3(0, 1, 0); }
static inline V3 lerp3(const V3& a, const V3& b, float t) { return a + (b - a) * t; }
static inline V3 mul3(const V3& a, const V3& b) { return V3(a.x * b.x, a.y * b.y, a.z * b.z); }
static inline float hlen(const V3& a) { return std::sqrt(a.x * a.x + a.z * a.z); }
static inline V3 flat(const V3& a) { return V3(a.x, 0, a.z); }

struct V4 { float x = 0, y = 0, z = 0, w = 0; V4() {} V4(float a, float b, float c, float d) : x(a), y(b), z(c), w(d) {} };
static inline V4 rgb(float r, float g, float b, float a = 1.f) { return V4(r, g, b, a); }
static inline V4 hexc(uint32_t h, float a = 1.f) { return V4(((h >> 16) & 255) / 255.f, ((h >> 8) & 255) / 255.f, (h & 255) / 255.f, a); }
static inline V4 mulc(V4 c, float s) { return V4(c.x * s, c.y * s, c.z * s, c.w); }
static inline V4 mixc(V4 a, V4 b, float t) { return V4(lerpf(a.x, b.x, t), lerpf(a.y, b.y, t), lerpf(a.z, b.z, t), lerpf(a.w, b.w, t)); }

struct M4 { float m[16]; };
static inline M4 m4id() { M4 r; memset(r.m, 0, sizeof(r.m)); r.m[0] = r.m[5] = r.m[10] = r.m[15] = 1.f; return r; }
static inline M4 operator*(const M4& a, const M4& b) {
    M4 r;
    for (int c = 0; c < 4; c++)
        for (int rr = 0; rr < 4; rr++) {
            float s = 0;
            for (int k = 0; k < 4; k++) s += a.m[k * 4 + rr] * b.m[c * 4 + k];
            r.m[c * 4 + rr] = s;
        }
    return r;
}
static inline V3 m4pt(const M4& a, const V3& p) {
    return V3(a.m[0] * p.x + a.m[4] * p.y + a.m[8] * p.z + a.m[12],
              a.m[1] * p.x + a.m[5] * p.y + a.m[9] * p.z + a.m[13],
              a.m[2] * p.x + a.m[6] * p.y + a.m[10] * p.z + a.m[14]);
}
static inline V4 m4v4(const M4& a, const V4& p) {
    return V4(a.m[0] * p.x + a.m[4] * p.y + a.m[8] * p.z + a.m[12] * p.w,
              a.m[1] * p.x + a.m[5] * p.y + a.m[9] * p.z + a.m[13] * p.w,
              a.m[2] * p.x + a.m[6] * p.y + a.m[10] * p.z + a.m[14] * p.w,
              a.m[3] * p.x + a.m[7] * p.y + a.m[11] * p.z + a.m[15] * p.w);
}
static inline V3 m4dir(const M4& a, const V3& p) {
    return V3(a.m[0] * p.x + a.m[4] * p.y + a.m[8] * p.z,
              a.m[1] * p.x + a.m[5] * p.y + a.m[9] * p.z,
              a.m[2] * p.x + a.m[6] * p.y + a.m[10] * p.z);
}
static inline M4 m4trans(const V3& t) { M4 r = m4id(); r.m[12] = t.x; r.m[13] = t.y; r.m[14] = t.z; return r; }
static inline M4 m4scale(const V3& s) { M4 r = m4id(); r.m[0] = s.x; r.m[5] = s.y; r.m[10] = s.z; return r; }
static inline M4 m4rotX(float a) { M4 r = m4id(); float c = std::cos(a), s = std::sin(a); r.m[5] = c; r.m[6] = s; r.m[9] = -s; r.m[10] = c; return r; }
static inline M4 m4rotY(float a) { M4 r = m4id(); float c = std::cos(a), s = std::sin(a); r.m[0] = c; r.m[2] = -s; r.m[8] = s; r.m[10] = c; return r; }
static inline M4 m4rotZ(float a) { M4 r = m4id(); float c = std::cos(a), s = std::sin(a); r.m[0] = c; r.m[1] = s; r.m[4] = -s; r.m[5] = c; return r; }
static inline M4 m4basis(const V3& X, const V3& Y, const V3& Z, const V3& O) {
    M4 r = m4id();
    r.m[0] = X.x; r.m[1] = X.y; r.m[2] = X.z;
    r.m[4] = Y.x; r.m[5] = Y.y; r.m[6] = Y.z;
    r.m[8] = Z.x; r.m[9] = Z.y; r.m[10] = Z.z;
    r.m[12] = O.x; r.m[13] = O.y; r.m[14] = O.z;
    return r;
}
static inline M4 m4persp(float fovy, float asp, float n, float f) {
    M4 r; memset(r.m, 0, sizeof(r.m));
    float t = 1.f / std::tan(fovy * 0.5f);
    r.m[0] = t / asp; r.m[5] = t; r.m[10] = (f + n) / (n - f); r.m[11] = -1.f; r.m[14] = 2.f * f * n / (n - f);
    return r;
}
static inline M4 m4ortho(float l, float rr, float b, float t, float n, float f) {
    M4 r = m4id();
    r.m[0] = 2.f / (rr - l); r.m[5] = 2.f / (t - b); r.m[10] = -2.f / (f - n);
    r.m[12] = -(rr + l) / (rr - l); r.m[13] = -(t + b) / (t - b); r.m[14] = -(f + n) / (f - n);
    return r;
}
static inline M4 m4look(const V3& eye, const V3& at, const V3& upv) {
    V3 f = norm(at - eye), s = norm(cross(f, upv)), u = cross(s, f);
    M4 r = m4id();
    r.m[0] = s.x; r.m[4] = s.y; r.m[8] = s.z;
    r.m[1] = u.x; r.m[5] = u.y; r.m[9] = u.z;
    r.m[2] = -f.x; r.m[6] = -f.y; r.m[10] = -f.z;
    r.m[12] = -dot(s, eye); r.m[13] = -dot(u, eye); r.m[14] = dot(f, eye);
    return r;
}
static M4 m4inv(const M4& M) {
    const float* m = M.m; float inv[16];
    inv[0] = m[5]*m[10]*m[15]-m[5]*m[11]*m[14]-m[9]*m[6]*m[15]+m[9]*m[7]*m[14]+m[13]*m[6]*m[11]-m[13]*m[7]*m[10];
    inv[4] = -m[4]*m[10]*m[15]+m[4]*m[11]*m[14]+m[8]*m[6]*m[15]-m[8]*m[7]*m[14]-m[12]*m[6]*m[11]+m[12]*m[7]*m[10];
    inv[8] = m[4]*m[9]*m[15]-m[4]*m[11]*m[13]-m[8]*m[5]*m[15]+m[8]*m[7]*m[13]+m[12]*m[5]*m[11]-m[12]*m[7]*m[9];
    inv[12] = -m[4]*m[9]*m[14]+m[4]*m[10]*m[13]+m[8]*m[5]*m[14]-m[8]*m[6]*m[13]-m[12]*m[5]*m[10]+m[12]*m[6]*m[9];
    inv[1] = -m[1]*m[10]*m[15]+m[1]*m[11]*m[14]+m[9]*m[2]*m[15]-m[9]*m[3]*m[14]-m[13]*m[2]*m[11]+m[13]*m[3]*m[10];
    inv[5] = m[0]*m[10]*m[15]-m[0]*m[11]*m[14]-m[8]*m[2]*m[15]+m[8]*m[3]*m[14]+m[12]*m[2]*m[11]-m[12]*m[3]*m[10];
    inv[9] = -m[0]*m[9]*m[15]+m[0]*m[11]*m[13]+m[8]*m[1]*m[15]-m[8]*m[3]*m[13]-m[12]*m[1]*m[11]+m[12]*m[3]*m[9];
    inv[13] = m[0]*m[9]*m[14]-m[0]*m[10]*m[13]-m[8]*m[1]*m[14]+m[8]*m[2]*m[13]+m[12]*m[1]*m[10]-m[12]*m[2]*m[9];
    inv[2] = m[1]*m[6]*m[15]-m[1]*m[7]*m[14]-m[5]*m[2]*m[15]+m[5]*m[3]*m[14]+m[13]*m[2]*m[7]-m[13]*m[3]*m[6];
    inv[6] = -m[0]*m[6]*m[15]+m[0]*m[7]*m[14]+m[4]*m[2]*m[15]-m[4]*m[3]*m[14]-m[12]*m[2]*m[7]+m[12]*m[3]*m[6];
    inv[10] = m[0]*m[5]*m[15]-m[0]*m[7]*m[13]-m[4]*m[1]*m[15]+m[4]*m[3]*m[13]+m[12]*m[1]*m[7]-m[12]*m[3]*m[5];
    inv[14] = -m[0]*m[5]*m[14]+m[0]*m[6]*m[13]+m[4]*m[1]*m[14]-m[4]*m[2]*m[13]-m[12]*m[1]*m[6]+m[12]*m[2]*m[5];
    inv[3] = -m[1]*m[6]*m[11]+m[1]*m[7]*m[10]+m[5]*m[2]*m[11]-m[5]*m[3]*m[10]-m[9]*m[2]*m[7]+m[9]*m[3]*m[6];
    inv[7] = m[0]*m[6]*m[11]-m[0]*m[7]*m[10]-m[4]*m[2]*m[11]+m[4]*m[3]*m[10]+m[8]*m[2]*m[7]-m[8]*m[3]*m[6];
    inv[11] = -m[0]*m[5]*m[11]+m[0]*m[7]*m[9]+m[4]*m[1]*m[11]-m[4]*m[3]*m[9]-m[8]*m[1]*m[7]+m[8]*m[3]*m[5];
    inv[15] = m[0]*m[5]*m[10]-m[0]*m[6]*m[9]-m[4]*m[1]*m[10]+m[4]*m[2]*m[9]+m[8]*m[1]*m[6]-m[8]*m[2]*m[5];
    float det = m[0] * inv[0] + m[1] * inv[4] + m[2] * inv[8] + m[3] * inv[12];
    M4 r; if (std::fabs(det) < 1e-12f) return m4id();
    det = 1.f / det; for (int i = 0; i < 16; i++) r.m[i] = inv[i] * det;
    return r;
}

struct Q { float x = 0, y = 0, z = 0, w = 1; Q() {} Q(float a, float b, float c, float d) : x(a), y(b), z(c), w(d) {} };
static inline Q qaxis(const V3& axis, float ang) { V3 a = norm(axis); float s = std::sin(ang * 0.5f); return Q(a.x * s, a.y * s, a.z * s, std::cos(ang * 0.5f)); }
static inline Q qmul(const Q& a, const Q& b) {
    return Q(a.w * b.x + a.x * b.w + a.y * b.z - a.z * b.y,
             a.w * b.y - a.x * b.z + a.y * b.w + a.z * b.x,
             a.w * b.z + a.x * b.y - a.y * b.x + a.z * b.w,
             a.w * b.w - a.x * b.x - a.y * b.y - a.z * b.z);
}
static inline Q qnormz(const Q& q) { float l = std::sqrt(q.x * q.x + q.y * q.y + q.z * q.z + q.w * q.w); if (l < 1e-8f) return Q(); return Q(q.x / l, q.y / l, q.z / l, q.w / l); }
static inline V3 qrot(const Q& q, const V3& v) {
    V3 u(q.x, q.y, q.z); float s = q.w;
    return u * (2.f * dot(u, v)) + v * (s * s - dot(u, u)) + cross(u, v) * (2.f * s);
}
static inline Q qslerp(Q a, Q b, float t) {
    float d = a.x * b.x + a.y * b.y + a.z * b.z + a.w * b.w;
    if (d < 0) { b = Q(-b.x, -b.y, -b.z, -b.w); d = -d; }
    if (d > 0.9995f) return qnormz(Q(lerpf(a.x, b.x, t), lerpf(a.y, b.y, t), lerpf(a.z, b.z, t), lerpf(a.w, b.w, t)));
    float th = std::acos(d), sn = std::sin(th);
    float wa = std::sin((1 - t) * th) / sn, wb = std::sin(t * th) / sn;
    return Q(a.x * wa + b.x * wb, a.y * wa + b.y * wb, a.z * wa + b.z * wb, a.w * wa + b.w * wb);
}
static inline M4 qmat(const Q& q, const V3& p) {
    V3 X = qrot(q, V3(1, 0, 0)), Y = qrot(q, V3(0, 1, 0)), Z = qrot(q, V3(0, 0, 1));
    return m4basis(X, Y, Z, p);
}
static Q qbasis(const V3& X, const V3& Y, const V3& Z) {
    float m00 = X.x, m11 = Y.y, m22 = Z.z, tr = m00 + m11 + m22; Q q;
    if (tr > 0) { float s = std::sqrt(tr + 1.f) * 2.f; q.w = 0.25f * s; q.x = (Y.z - Z.y) / s; q.y = (Z.x - X.z) / s; q.z = (X.y - Y.x) / s; }
    else if (m00 > m11 && m00 > m22) { float s = std::sqrt(1.f + m00 - m11 - m22) * 2.f; q.w = (Y.z - Z.y) / s; q.x = 0.25f * s; q.y = (Y.x + X.y) / s; q.z = (Z.x + X.z) / s; }
    else if (m11 > m22) { float s = std::sqrt(1.f + m11 - m00 - m22) * 2.f; q.w = (Z.x - X.z) / s; q.x = (Y.x + X.y) / s; q.y = 0.25f * s; q.z = (Z.y + Y.z) / s; }
    else { float s = std::sqrt(1.f + m22 - m00 - m11) * 2.f; q.w = (X.y - Y.x) / s; q.x = (Z.x + X.z) / s; q.y = (Z.y + Y.z) / s; q.z = 0.25f * s; }
    return qnormz(q);
}

// ---------------------------------------------------------------------------
//  Noise / RNG
// ---------------------------------------------------------------------------
static inline uint32_t hash32(uint32_t x) { x ^= x >> 16; x *= 0x7feb352dU; x ^= x >> 15; x *= 0x846ca68bU; x ^= x >> 16; return x; }
static inline float hash2f(int x, int y) { return (hash32((uint32_t)x * 73856093U ^ hash32((uint32_t)y * 19349663U + 12345U)) & 0xffffff) / 16777215.f; }
static inline float hash1f(int x) { return (hash32((uint32_t)x * 2654435761U + 977U) & 0xffffff) / 16777215.f; }
static float vnoise2(float x, float y) {
    int ix = (int)std::floor(x), iy = (int)std::floor(y); float fx = x - ix, fy = y - iy;
    float ux = fx * fx * (3 - 2 * fx), uy = fy * fy * (3 - 2 * fy);
    float a = hash2f(ix, iy), b = hash2f(ix + 1, iy), c = hash2f(ix, iy + 1), d = hash2f(ix + 1, iy + 1);
    return lerpf(lerpf(a, b, ux), lerpf(c, d, ux), uy);
}
static float fbm2(float x, float y, int oct = 4) {
    float s = 0, a = 0.5f;
    for (int i = 0; i < oct; i++) { s += a * vnoise2(x, y); x = x * 2.03f + 1.7f; y = y * 2.03f + 9.2f; a *= 0.5f; }
    return s;
}
struct Rng {
    uint32_t s;
    explicit Rng(uint32_t seed = 1234567u) : s(seed ? seed : 1u) {}
    uint32_t u() { s ^= s << 13; s ^= s >> 17; s ^= s << 5; return s; }
    float f() { return (u() & 0xffffff) / 16777216.f; }
    float r(float a, float b) { return a + (b - a) * f(); }
    int i(int n) { return (int)(u() % (uint32_t)(n > 0 ? n : 1)); }
    bool chance(float p) { return f() < p; }
};
static Rng g_rng(0xC0FFEEu);

// ---------------------------------------------------------------------------
//  Mesh building (all geometry is generated here)
// ---------------------------------------------------------------------------
enum Mat { M_PLAIN = 0, M_TEX = 1, M_BRICK = 2, M_ASPHALT = 3, M_CONCRETE = 4, M_WOOD = 5, M_GLASS = 6,
           M_EMIT = 7, M_GRASS = 8, M_PUDDLE = 9, M_METAL = 10, M_SIDING = 11, M_GRANITE = 12, M_POOL = 13 };

struct Vtx { float px, py, pz, nx, ny, nz, r, g, b, a, u, v, m; };

struct Mesh {
    std::vector<Vtx> v;
    void clear() { v.clear(); }
    inline void vert(const V3& p, const V3& n, const V4& c, V2 uv, float m) {
        v.push_back({p.x, p.y, p.z, n.x, n.y, n.z, c.x, c.y, c.z, c.w, uv.x, uv.y, m});
    }
    void tri(const V3& a, const V3& b, const V3& c, const V4& col, float m, V2 ua = V2(), V2 ub = V2(), V2 uc = V2()) {
        V3 n = norm(cross(b - a, c - a));
        vert(a, n, col, ua, m); vert(b, n, col, ub, m); vert(c, n, col, uc, m);
    }
    // a,b,c,d counter-clockwise seen from the front
    void quad(const V3& a, const V3& b, const V3& c, const V3& d, const V4& col, float m,
              V2 ua = V2(0, 1), V2 ub = V2(1, 1), V2 uc = V2(1, 0), V2 ud = V2(0, 0)) {
        V3 n = norm(cross(b - a, c - a) + cross(c - a, d - a));
        vert(a, n, col, ua, m); vert(b, n, col, ub, m); vert(c, n, col, uc, m);
        vert(a, n, col, ua, m); vert(c, n, col, uc, m); vert(d, n, col, ud, m);
    }
    // textured quad with uv rect (u0,v0)-(u1,v1): a=bottom-left b=bottom-right c=top-right d=top-left
    void quadUV(const V3& a, const V3& b, const V3& c, const V3& d, const V4& col, float m, float u0, float v0, float u1, float v1) {
        quad(a, b, c, d, col, m, V2(u0, v1), V2(u1, v1), V2(u1, v0), V2(u0, v0));
    }
    // box centered at origin of xf, half extents h
    void box(const M4& xf, const V3& h, const V4& col, float m) {
        V3 c[8];
        for (int i = 0; i < 8; i++) c[i] = m4pt(xf, V3((i & 1) ? h.x : -h.x, (i & 2) ? h.y : -h.y, (i & 4) ? h.z : -h.z));
        quad(c[4], c[5], c[7], c[6], col, m); // +z
        quad(c[1], c[0], c[2], c[3], col, m); // -z
        quad(c[5], c[1], c[3], c[7], col, m); // +x
        quad(c[0], c[4], c[6], c[2], col, m); // -x
        quad(c[2], c[6], c[7], c[3], col, m); // +y
        quad(c[0], c[1], c[5], c[4], col, m); // -y
    }
    void boxAt(const V3& center, const V3& h, const V4& col, float m) { box(m4trans(center), h, col, m); }
    // axis-aligned box from min to max
    void aabb(const V3& mn, const V3& mx, const V4& col, float m) { boxAt((mn + mx) * 0.5f, (mx - mn) * 0.5f, col, m); }
    // aabb with separate top material/color
    void aabb2(const V3& mn, const V3& mx, const V4& side, float ms, const V4& top, float mt) {
        V3 c[8];
        for (int i = 0; i < 8; i++) c[i] = V3((i & 1) ? mx.x : mn.x, (i & 2) ? mx.y : mn.y, (i & 4) ? mx.z : mn.z);
        quad(c[4], c[5], c[7], c[6], side, ms); quad(c[1], c[0], c[2], c[3], side, ms);
        quad(c[5], c[1], c[3], c[7], side, ms); quad(c[0], c[4], c[6], c[2], side, ms);
        quad(c[2], c[6], c[7], c[3], top, mt);
    }
    // tapered cylinder along local +y from 0..h
    void cyl(const M4& xf, float r0, float r1, float h, int seg, const V4& col, float m, bool caps = true) {
        float slope = (r0 - r1) / std::max(h, 1e-4f);
        for (int i = 0; i < seg; i++) {
            float a0 = TAU * i / seg, a1 = TAU * (i + 1) / seg;
            V3 d0(std::cos(a0), 0, std::sin(a0)), d1(std::cos(a1), 0, std::sin(a1));
            V3 p0 = m4pt(xf, d0 * r0), p1 = m4pt(xf, d1 * r0), p2 = m4pt(xf, d1 * r1 + V3(0, h, 0)), p3 = m4pt(xf, d0 * r1 + V3(0, h, 0));
            V3 n0 = norm(m4dir(xf, norm(d0 + V3(0, slope, 0)))), n1 = norm(m4dir(xf, norm(d1 + V3(0, slope, 0))));
            vert(p0, n0, col, V2(), m); vert(p3, n0, col, V2(), m); vert(p2, n1, col, V2(), m);
            vert(p0, n0, col, V2(), m); vert(p2, n1, col, V2(), m); vert(p1, n1, col, V2(), m);
            if (caps) {
                V3 top = m4pt(xf, V3(0, h, 0)), bot = m4pt(xf, V3(0, 0, 0));
                if (r1 > 0.0005f) tri(top, p2, p3, col, m);
                if (r0 > 0.0005f) tri(bot, p0, p1, col, m);
            }
        }
    }
    // cylinder between two points
    void limb(const V3& a, const V3& b, float ra, float rb, const V4& col, float m, int seg = 8, bool caps = true) {
        V3 d = b - a; float L = len(d); if (L < 1e-5f) return;
        V3 y = d / L; V3 t = std::fabs(y.y) < 0.95f ? V3(0, 1, 0) : V3(1, 0, 0);
        V3 x = norm(cross(t, y)), z = cross(x, y);
        cyl(m4basis(x, y, z, a), ra, rb, L, seg, col, m, caps);
    }
    void sphere(const M4& xf, float r, int seg, int rings, const V4& col, float m) {
        for (int j = 0; j < rings; j++) {
            float t0 = PI * j / rings - PI / 2, t1 = PI * (j + 1) / rings - PI / 2;
            for (int i = 0; i < seg; i++) {
                float a0 = TAU * i / seg, a1 = TAU * (i + 1) / seg;
                V3 d00(std::cos(t0) * std::cos(a0), std::sin(t0), std::cos(t0) * std::sin(a0));
                V3 d01(std::cos(t0) * std::cos(a1), std::sin(t0), std::cos(t0) * std::sin(a1));
                V3 d10(std::cos(t1) * std::cos(a0), std::sin(t1), std::cos(t1) * std::sin(a0));
                V3 d11(std::cos(t1) * std::cos(a1), std::sin(t1), std::cos(t1) * std::sin(a1));
                V3 p00 = m4pt(xf, d00 * r), p01 = m4pt(xf, d01 * r), p10 = m4pt(xf, d10 * r), p11 = m4pt(xf, d11 * r);
                V3 n00 = norm(m4dir(xf, d00)), n01 = norm(m4dir(xf, d01)), n10 = norm(m4dir(xf, d10)), n11 = norm(m4dir(xf, d11));
                vert(p00, n00, col, V2(), m); vert(p10, n10, col, V2(), m); vert(p11, n11, col, V2(), m);
                vert(p00, n00, col, V2(), m); vert(p11, n11, col, V2(), m); vert(p01, n01, col, V2(), m);
            }
        }
    }
    void ball(const V3& c, float r, const V4& col, float m, int seg = 8, int rings = 5) { sphere(m4trans(c), r, seg, rings, col, m); }
    void ellipsoid(const M4& xf, const V3& rad, const V4& col, float m, int seg = 10, int rings = 6) {
        sphere(xf * m4scale(rad), 1.f, seg, rings, col, m);
    }
    // append another mesh transformed (normals renormalized)
    void append(const Mesh& o, const M4& xf) {
        size_t base = v.size(); v.resize(base + o.v.size());
        for (size_t i = 0; i < o.v.size(); i++) {
            const Vtx& s = o.v[i]; Vtx& d = v[base + i]; d = s;
            V3 p = m4pt(xf, V3(s.px, s.py, s.pz)); V3 n = norm(m4dir(xf, V3(s.nx, s.ny, s.nz)));
            d.px = p.x; d.py = p.y; d.pz = p.z; d.nx = n.x; d.ny = n.y; d.nz = n.z;
        }
    }
    void appendTint(const Mesh& o, const M4& xf, const V4& tint) {
        size_t base = v.size(); append(o, xf);
        for (size_t i = base; i < v.size(); i++) { v[i].r *= tint.x; v[i].g *= tint.y; v[i].b *= tint.z; }
    }
};

struct GpuMesh {
    GLuint vao = 0, vbo = 0; int count = 0;
    void init() {
        glGenVertexArrays(1, &vao); glGenBuffers(1, &vbo);
        glBindVertexArray(vao); glBindBuffer(GL_ARRAY_BUFFER, vbo);
        const GLsizei st = sizeof(Vtx);
        glEnableVertexAttribArray(0); glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, st, (void*)0);
        glEnableVertexAttribArray(1); glVertexAttribPointer(1, 3, GL_FLOAT, GL_FALSE, st, (void*)(3 * 4));
        glEnableVertexAttribArray(2); glVertexAttribPointer(2, 4, GL_FLOAT, GL_FALSE, st, (void*)(6 * 4));
        glEnableVertexAttribArray(3); glVertexAttribPointer(3, 2, GL_FLOAT, GL_FALSE, st, (void*)(10 * 4));
        glEnableVertexAttribArray(4); glVertexAttribPointer(4, 1, GL_FLOAT, GL_FALSE, st, (void*)(12 * 4));
        glBindVertexArray(0);
    }
    void upload(const Mesh& m, bool dynamic) {
        if (!vao) init();
        glBindBuffer(GL_ARRAY_BUFFER, vbo);
        glBufferData(GL_ARRAY_BUFFER, (GLsizeiptr)(m.v.size() * sizeof(Vtx)), m.v.empty() ? nullptr : m.v.data(), dynamic ? GL_STREAM_DRAW : GL_STATIC_DRAW);
        count = (int)m.v.size();
    }
    void draw() const { if (!count) return; glBindVertexArray(vao); glDrawArrays(GL_TRIANGLES, 0, count); }
};

// ---------------------------------------------------------------------------
//  5x7 pixel font (used for HUD + painted into the texture atlas)
// ---------------------------------------------------------------------------
static const char* FONT_CHARS = "ABCDEFGHIJKLMNOPQRSTUVWXYZ0123456789!?.,:-+/'\"()%#*<>=_&@$[]|^";
static const char* FONT_GLYPHS[] = {
    ".###.#...##...######...##...##...#", // A (35 chars, 7 rows x 5)
};
// Glyphs written as 7 rows of 5 for readability
static const char* FONT_ROWS[][7] = {
    {".###.","#...#","#...#","#####","#...#","#...#","#...#"}, // A
    {"####.","#...#","#...#","####.","#...#","#...#","####."}, // B
    {".###.","#...#","#....","#....","#....","#...#",".###."}, // C
    {"####.","#...#","#...#","#...#","#...#","#...#","####."}, // D
    {"#####","#....","#....","####.","#....","#....","#####"}, // E
    {"#####","#....","#....","####.","#....","#....","#...."}, // F
    {".###.","#...#","#....","#.###","#...#","#...#",".####"}, // G
    {"#...#","#...#","#...#","#####","#...#","#...#","#...#"}, // H
    {".###.","..#..","..#..","..#..","..#..","..#..",".###."}, // I
    {"..###","...#.","...#.","...#.","...#.","#..#.",".##.."}, // J
    {"#...#","#..#.","#.#..","##...","#.#..","#..#.","#...#"}, // K
    {"#....","#....","#....","#....","#....","#....","#####"}, // L
    {"#...#","##.##","#.#.#","#.#.#","#...#","#...#","#...#"}, // M
    {"#...#","#...#","##..#","#.#.#","#..##","#...#","#...#"}, // N
    {".###.","#...#","#...#","#...#","#...#","#...#",".###."}, // O
    {"####.","#...#","#...#","####.","#....","#....","#...."}, // P
    {".###.","#...#","#...#","#...#","#.#.#","#..#.",".##.#"}, // Q
    {"####.","#...#","#...#","####.","#.#..","#..#.","#...#"}, // R
    {".####","#....","#....",".###.","....#","....#","####."}, // S
    {"#####","..#..","..#..","..#..","..#..","..#..","..#.."}, // T
    {"#...#","#...#","#...#","#...#","#...#","#...#",".###."}, // U
    {"#...#","#...#","#...#","#...#","#...#",".#.#.","..#.."}, // V
    {"#...#","#...#","#...#","#.#.#","#.#.#","#.#.#",".#.#."}, // W
    {"#...#","#...#",".#.#.","..#..",".#.#.","#...#","#...#"}, // X
    {"#...#","#...#",".#.#.","..#..","..#..","..#..","..#.."}, // Y
    {"#####","....#","...#.","..#..",".#...","#....","#####"}, // Z
    {".###.","#...#","#..##","#.#.#","##..#","#...#",".###."}, // 0
    {"..#..",".##..","..#..","..#..","..#..","..#..",".###."}, // 1
    {".###.","#...#","....#","...#.","..#..",".#...","#####"}, // 2
    {"####.","....#","....#",".###.","....#","....#","####."}, // 3
    {"...#.","..##.",".#.#.","#..#.","#####","...#.","...#."}, // 4
    {"#####","#....","####.","....#","....#","#...#",".###."}, // 5
    {"..##.",".#...","#....","####.","#...#","#...#",".###."}, // 6
    {"#####","....#","...#.","..#..",".#...",".#...",".#..."}, // 7
    {".###.","#...#","#...#",".###.","#...#","#...#",".###."}, // 8
    {".###.","#...#","#...#",".####","....#","...#.",".##.."}, // 9
    {"..#..","..#..","..#..","..#..","..#..",".....","..#.."}, // !
    {".###.","#...#","....#","...#.","..#..",".....","..#.."}, // ?
    {".....",".....",".....",".....",".....",".##..",".##.."}, // .
    {".....",".....",".....",".....",".##..","..#..",".#..."}, // ,
    {".....",".##..",".##..",".....",".##..",".##..","....."}, // :
    {".....",".....",".....","#####",".....",".....","....."}, // -
    {".....","..#..","..#..","#####","..#..","..#..","....."}, // +
    {"....#","....#","...#.","..#..",".#...","#....","#...."}, // /
    {"..#..","..#..",".#...",".....",".....",".....","....."}, // '
    {".#.#.",".#.#.",".....",".....",".....",".....","....."}, // "
    {"...#.","..#..",".#...",".#...",".#...","..#..","...#."}, // (
    {".#...","..#..","...#.","...#.","...#.","..#..",".#..."}, // )
    {"##..#","##..#","...#.","..#..",".#...","#..##","#..##"}, // %
    {".#.#.",".#.#.","#####",".#.#.","#####",".#.#.",".#.#."}, // #
    {".....","#.#.#",".###.","#####",".###.","#.#.#","....."}, // *
    {"...#.","..#..",".#...","#....",".#...","..#..","...#."}, // <
    {".#...","..#..","...#.","....#","...#.","..#..",".#..."}, // >
    {".....",".....","#####",".....","#####",".....","....."}, // =
    {".....",".....",".....",".....",".....",".....","#####"}, // _
    {".##..","#..#.","#.#..",".#...","#.#.#","#..#.",".##.#"}, // &
    {".###.","#...#","#.###","#.#.#","#.###","#....",".###."}, // @
    {"..#..",".####","#.#..",".###.","..#.#","####.","..#.."}, // $
    {".###.",".#...",".#...",".#...",".#...",".#...",".###."}, // [
    {".###.","...#.","...#.","...#.","...#.","...#.",".###."}, // ]
    {"..#..","..#..","..#..","..#..","..#..","..#..","..#.."}, // |
    {"..#..",".###.","#.#.#","..#..","..#..","..#..","....."}, // ^
};
static uint8_t g_font[128][7]; // bit rows, bit4 = leftmost
static void initFont() {
    memset(g_font, 0, sizeof(g_font));
    int n = (int)strlen(FONT_CHARS);
    for (int i = 0; i < n; i++) {
        unsigned char ch = (unsigned char)FONT_CHARS[i];
        for (int r = 0; r < 7; r++) {
            uint8_t bits = 0;
            for (int c = 0; c < 5; c++) if (FONT_ROWS[i][r][c] == '#') bits |= (uint8_t)(1 << (4 - c));
            g_font[ch][r] = bits;
        }
    }
    for (int c = 'a'; c <= 'z'; c++) memcpy(g_font[c], g_font[c - 32], 7);
    (void)FONT_GLYPHS;
}

// ---------------------------------------------------------------------------
//  CPU canvas -> texture atlas (billboards, signs, decals, deck graphics)
// ---------------------------------------------------------------------------
static inline uint32_t RGBA8(int r, int g, int b, int a = 255) {
    return (uint32_t)(r & 255) | ((uint32_t)(g & 255) << 8) | ((uint32_t)(b & 255) << 16) | ((uint32_t)(a & 255) << 24);
}
static inline uint32_t HEX8(uint32_t h, int a = 255) { return RGBA8((h >> 16) & 255, (h >> 8) & 255, h & 255, a); }

struct Rect { int x, y, w, h; };
struct Canvas {
    int W, H; std::vector<uint32_t> px;
    int packX = 0, packY = 0, rowH = 0;
    Canvas(int w, int h) : W(w), H(h), px((size_t)w * h, RGBA8(255, 255, 255, 255)) {}
    Rect alloc(int w, int h) {
        if (packX + w > W) { packX = 0; packY += rowH + 2; rowH = 0; }
        Rect r{packX, packY, w, h}; packX += w + 2; rowH = std::max(rowH, h);
        if (packY + h > H) { fprintf(stderr, "atlas full\n"); r.y = 0; }
        return r;
    }
    inline void put(int x, int y, uint32_t c) { if (x >= 0 && y >= 0 && x < W && y < H) px[(size_t)y * W + x] = c; }
    inline void blend(int x, int y, uint32_t c) {
        if (x < 0 || y < 0 || x >= W || y >= H) return;
        uint32_t& d = px[(size_t)y * W + x]; int a = (c >> 24) & 255; if (a == 255) { d = c; return; }
        int ia = 255 - a;
        int r = ((c & 255) * a + (d & 255) * ia) / 255, g = (((c >> 8) & 255) * a + ((d >> 8) & 255) * ia) / 255;
        int b = (((c >> 16) & 255) * a + ((d >> 16) & 255) * ia) / 255; int da = std::max<int>(a, (d >> 24) & 255);
        d = RGBA8(r, g, b, da);
    }
    void fill(int x, int y, int w, int h, uint32_t c) { for (int j = y; j < y + h; j++) for (int i = x; i < x + w; i++) blend(i, j, c); }
    void fillR(const Rect& r, uint32_t c) { for (int j = r.y; j < r.y + r.h; j++) for (int i = r.x; i < r.x + r.w; i++) put(i, j, c); }
    void gradV(const Rect& r, uint32_t c0, uint32_t c1) {
        for (int j = 0; j < r.h; j++) {
            float t = (float)j / std::max(1, r.h - 1);
            int R = (int)lerpf((float)(c0 & 255), (float)(c1 & 255), t), G = (int)lerpf((float)((c0 >> 8) & 255), (float)((c1 >> 8) & 255), t);
            int B = (int)lerpf((float)((c0 >> 16) & 255), (float)((c1 >> 16) & 255), t);
            for (int i = 0; i < r.w; i++) put(r.x + i, r.y + j, RGBA8(R, G, B, 255));
        }
    }
    void circle(float cx, float cy, float rad, uint32_t c) {
        for (int j = (int)(cy - rad - 1); j <= (int)(cy + rad + 1); j++)
            for (int i = (int)(cx - rad - 1); i <= (int)(cx + rad + 1); i++) {
                float d = std::sqrt((i + 0.5f - cx) * (i + 0.5f - cx) + (j + 0.5f - cy) * (j + 0.5f - cy));
                float cov = sat(rad - d + 0.5f);
                if (cov > 0) { int a = (int)(((c >> 24) & 255) * cov); blend(i, j, (c & 0xffffff) | ((uint32_t)a << 24)); }
            }
    }
    void line(float x0, float y0, float x1, float y1, float w, uint32_t c) {
        float L = std::sqrt((x1 - x0) * (x1 - x0) + (y1 - y0) * (y1 - y0)); int n = (int)(L / 0.7f) + 1;
        for (int k = 0; k <= n; k++) { float t = (float)k / n; circle(lerpf(x0, x1, t), lerpf(y0, y1, t), w * 0.5f, c); }
    }
    int textW(const char* s, int sc) { return (int)strlen(s) * 6 * sc - sc; }
    void text(int x, int y, const char* s, int sc, uint32_t c) {
        for (int k = 0; s[k]; k++) {
            unsigned char ch = (unsigned char)s[k];
            if (ch < 128) for (int r = 0; r < 7; r++) for (int q = 0; q < 5; q++)
                if (g_font[ch][r] & (1 << (4 - q))) fill(x + q * sc, y + r * sc, sc, sc, c);
            x += 6 * sc;
        }
    }
    void textC(const Rect& r, int y, const char* s, int sc, uint32_t c, bool shadow = true) {
        int w = textW(s, sc); int x = r.x + (r.w - w) / 2;
        if (shadow) text(x + std::max(1, sc / 3), y + std::max(1, sc / 3), s, sc, RGBA8(0, 0, 0, 120));
        text(x, y, s, sc, c);
    }
    // fit text to width
    void textFit(const Rect& r, int y, const char* s, int maxSc, uint32_t c, bool shadow = true) {
        int sc = maxSc; while (sc > 1 && textW(s, sc) > r.w - 12) sc--;
        textC(r, y, s, sc, c, shadow);
    }
    void noise(const Rect& r, int amt, uint32_t seed) {
        for (int j = 0; j < r.h; j++) for (int i = 0; i < r.w; i++) {
            uint32_t& d = px[(size_t)(r.y + j) * W + r.x + i]; int n = (int)(hash32(seed + i * 7919 + j * 104729) % (amt * 2 + 1)) - amt;
            int R = std::clamp((int)(d & 255) + n, 0, 255), G = std::clamp((int)((d >> 8) & 255) + n, 0, 255), B = std::clamp((int)((d >> 16) & 255) + n, 0, 255);
            d = RGBA8(R, G, B, (d >> 24) & 255);
        }
    }
};

struct UVR { float u0, v0, u1, v1; };
static UVR uvOf(const Canvas& c, const Rect& r) {
    return UVR{(r.x + 0.5f) / c.W, (r.y + 0.5f) / c.H, (r.x + r.w - 0.5f) / c.W, (r.y + r.h - 0.5f) / c.H};
}

struct AtlasRegions {
    UVR white;
    UVR billboard[10]; int nBillboards = 0;
    UVR poster[8]; int nPosters = 0;
    UVR cafeSign[6]; int nCafe = 0;
    UVR deckBottom, deckGrip, robocab, cableSign, streetcarSign, clock, pierSign, stopSign, streetSign[4], botDecal, awning[4], menuBoard, number26;
};
static AtlasRegions g_uv;

static void paintBillboard(Canvas& cv, const Rect& r, uint32_t bg0, uint32_t bg1, const char* brand, const char* line1, const char* line2, uint32_t fg, int deco) {
    cv.gradV(r, bg0, bg1);
    // decorative shapes
    Rng rr(hash32((uint32_t)(r.x * 31 + r.y * 17 + deco)));
    if (deco == 0) { for (int i = 0; i < 6; i++) cv.circle(r.x + rr.r(0, (float)r.w), r.y + rr.r(0, (float)r.h), rr.r(20, 70), RGBA8(255, 255, 255, 28)); }
    if (deco == 1) { for (int i = 0; i < 14; i++) cv.line((float)r.x + i * 40, (float)r.y + r.h, (float)r.x + i * 40 + 120, (float)r.y, 6, RGBA8(255, 255, 255, 30)); }
    if (deco == 2) { // neural net nodes
        for (int i = 0; i < 9; i++) for (int j = 0; j < 9; j++) if (rr.chance(0.18f)) cv.line(r.x + r.w - 160 + i * 16.f, r.y + 40 + j * 20.f, r.x + r.w - 160 + ((i + 3) % 9) * 16.f, r.y + 40 + ((j + 2) % 9) * 20.f, 2, RGBA8(255, 255, 255, 70));
        for (int i = 0; i < 9; i++) for (int j = 0; j < 9; j++) if (rr.chance(0.4f)) cv.circle(r.x + r.w - 160 + i * 16.f, r.y + 40 + j * 20.f, 4, RGBA8(255, 255, 255, 140));
    }
    if (deco == 3) { cv.circle(r.x + r.w * 0.82f, r.y + r.h * 0.45f, 70, RGBA8(255, 230, 120, 200)); cv.circle(r.x + r.w * 0.82f, r.y + r.h * 0.45f, 52, RGBA8(255, 200, 80, 255)); }
    // frame
    cv.fill(r.x, r.y, r.w, 6, RGBA8(255, 255, 255, 200)); cv.fill(r.x, r.y + r.h - 6, r.w, 6, RGBA8(255, 255, 255, 200));
    cv.textFit(Rect{r.x, r.y, r.w, r.h}, r.y + 22, brand, 9, fg);
    cv.textFit(Rect{r.x, r.y, r.w, r.h}, r.y + 120, line1, 5, RGBA8(255, 255, 255));
    cv.textFit(Rect{r.x, r.y, r.w, r.h}, r.y + 175, line2, 4, RGBA8(255, 255, 255, 230));
    cv.noise(r, 6, (uint32_t)deco * 77u + 3u);
}

static Canvas* buildAtlas() {
    Canvas* cvp = new Canvas(2048, 2048); Canvas& cv = *cvp;
    Rect w = cv.alloc(8, 8); cv.fillR(w, RGBA8(255, 255, 255)); g_uv.white = uvOf(cv, w);
    struct BB { uint32_t a, b; const char* brand; const char* l1; const char* l2; uint32_t fg; int deco; };
    BB bbs[] = {
        {0x6a11cb, 0x2575fc, "NEURALLY", "YOUR CO-FOUNDER IS A GPU", "NOW IN PRIVATE BETA (FOREVER)", HEX8(0xfff35c), 2},
        {0xff512f, 0xdd2476, "TOKENFLOW", "WE PIVOTED TO SKATEBOARDS", "SERIES Z  -  EST. LAST TUESDAY", HEX8(0xffffff), 1},
        {0x11998e, 0x38ef7d, "LATENT.SPACE", "VIBE CODE YOUR WEDDING", "VOWS GENERATED IN 0.3 SEC", HEX8(0x10213a), 0},
        {0xf7971e, 0xffd200, "AGENTIC SOURDOUGH", "THE STARTER THAT STARTS ITSELF", "FEED IT TOKENS, NOT FLOUR", HEX8(0x5a1e00), 3},
        {0x232526, 0x414345, "ROBOCAB", "NO DRIVER. NO SMALL TALK.", "YIELDING TO SKATERS SINCE 2025", HEX8(0x38f2ff), 1},
        {0x0f2027, 0x2c5364, "FOGCHAIN", "PUT KARL ON THE BLOCKCHAIN", "DECENTRALIZED DRIZZLE", HEX8(0xbfe9ff), 0},
        {0x8e2de2, 0x4a00e0, "SERIES Z", "NOW HIRING: ONE (1) HUMAN", "MUST LOVE PROMPTS + BURRITOS", HEX8(0xff9de2), 2},
        {0x56ab2f, 0xa8e063, "MATCHA LLM", "NOW 40% MORE ZEN", "ASK IT ANYTHING. IT'S CALM.", HEX8(0x1d3b0a), 3},
        {0xcb356b, 0xbd3f32, "PROMPT RESPONSIBLY", "A MESSAGE FROM YOUR TOASTER", "IT HAS FEELINGS NOW", HEX8(0xffffff), 0},
        {0x1a2a6c, 0xb21f1f, "HYPERNAP", "AI THAT NAPS SO YOU DON'T", "SLEEP-AS-A-SERVICE", HEX8(0xfdbb2d), 1},
    };
    for (int i = 0; i < 10; i++) {
        Rect r = cv.alloc(512, 256);
        paintBillboard(cv, r, HEX8(bbs[i].a), HEX8(bbs[i].b), bbs[i].brand, bbs[i].l1, bbs[i].l2, bbs[i].fg, bbs[i].deco);
        g_uv.billboard[i] = uvOf(cv, r);
    }
    g_uv.nBillboards = 10;
    // street posters
    struct PO { uint32_t bg; const char* a; const char* b; const char* c; };
    PO pos[] = {
        {0xffe14d, "LOST:", "MY API KEY", "REWARD: 1 BOBA"},
        {0xff4d6d, "FOG FEST", "2026", "PIER 26 / SAT"},
        {0x4dd2ff, "AI ART", "SHOW", "HUMANS WELCOME"},
        {0x111111, "SKATE", "OR DIE(T)", "LOCALS ONLY"},
        {0x9bff7a, "HACK", "NIGHT", "FREE PIZZA"},
        {0xffffff, "HAVE YOU", "SEEN KARL?", "LAST SEEN: EVERYWHERE"},
        {0xff9f43, "BOOM BAP", "BLOCK PARTY", "FRI 9PM"},
        {0xc56cf0, "ROBOTS", "NEED HUGS", "TOO"},
    };
    for (int i = 0; i < 8; i++) {
        Rect r = cv.alloc(128, 192); cv.fillR(r, HEX8(pos[i].bg));
        uint32_t fg = (pos[i].bg == 0x111111) ? RGBA8(255, 255, 255) : RGBA8(20, 20, 20);
        cv.textFit(r, r.y + 18, pos[i].a, 4, fg, false); cv.textFit(r, r.y + 62, pos[i].b, 4, fg, false);
        cv.fill(r.x + 14, r.y + 104, 100, 40, RGBA8(0, 0, 0, 40)); cv.circle(r.x + 64.f, r.y + 124.f, 16, fg);
        cv.textFit(r, r.y + 160, pos[i].c, 2, fg, false); cv.noise(r, 14, 99u + i);
        g_uv.poster[i] = uvOf(cv, r);
    }
    g_uv.nPosters = 8;
    // cafe signs
    struct CS { uint32_t bg; uint32_t fg; const char* t; };
    CS cs[] = { {0x2f5d34, 0xd9f7c4, "MATCHA & BOBA"}, {0x6b3e1f, 0xffe8b0, "KARL'S SOURDOUGH"}, {0xffb7c5, 0x5b1030, "BOBA BAE"},
                {0x1d1d1d, 0xffcc00, "THE DAILY GRIND"}, {0xf5f0e1, 0x8c2f1b, "FOG CITY BAKERY"}, {0x0d3b66, 0xfaf0ca, "CAFE LATENTE"} };
    for (int i = 0; i < 6; i++) {
        Rect r = cv.alloc(512, 96); cv.fillR(r, HEX8(cs[i].bg)); cv.fill(r.x, r.y, r.w, 5, HEX8(cs[i].fg)); cv.fill(r.x, r.y + r.h - 5, r.w, 5, HEX8(cs[i].fg));
        cv.textFit(r, r.y + 20, cs[i].t, 8, HEX8(cs[i].fg)); g_uv.cafeSign[i] = uvOf(cv, r);
    }
    g_uv.nCafe = 6;
    // awnings (stripes)
    uint32_t aw[4][2] = {{0x2f5d34, 0xf3f3e6}, {0xb22234, 0xffffff}, {0xff8fab, 0xffffff}, {0x1d3557, 0xf1faee}};
    for (int i = 0; i < 4; i++) {
        Rect r = cv.alloc(128, 64);
        for (int x = 0; x < r.w; x++) for (int y = 0; y < r.h; y++) cv.put(r.x + x, r.y + y, ((x / 16) % 2) ? HEX8(aw[i][0]) : HEX8(aw[i][1]));
        g_uv.awning[i] = uvOf(cv, r);
    }
    // deck bottom graphic
    {
        Rect r = cv.alloc(512, 128); cv.gradV(r, HEX8(0xff6b35), HEX8(0x7b2cbf));
        cv.circle(r.x + 256.f, r.y + 80.f, 46, RGBA8(255, 214, 90, 255));
        for (int i = 0; i < 2; i++) { float tx = r.x + 150.f + i * 212; cv.fill((int)tx - 6, r.y + 20, 12, 108, RGBA8(200, 40, 30)); cv.fill((int)tx - 14, r.y + 34, 28, 6, RGBA8(200, 40, 30)); }
        for (int k = 0; k <= 40; k++) { float t = k / 40.f; float x = r.x + 150 + 212 * t; float y = r.y + 22 + 50 * (1 - 4 * (t - 0.5f) * (t - 0.5f)); cv.circle(x, y, 2, RGBA8(200, 40, 30)); }
        cv.fill(r.x, r.y + 96, r.w, 8, RGBA8(200, 40, 30));
        cv.textC(r, r.y + 8, "FOG CITY", 4, RGBA8(255, 255, 255)); cv.textC(r, r.y + 106, "SF 2026", 2, RGBA8(255, 255, 255));
        g_uv.deckBottom = uvOf(cv, r);
    }
    {
        Rect r = cv.alloc(256, 64); cv.fillR(r, RGBA8(28, 28, 30)); cv.noise(r, 18, 4242u); g_uv.deckGrip = uvOf(cv, r);
    }
    {
        Rect r = cv.alloc(256, 64); cv.fillR(r, RGBA8(0, 0, 0, 0));
        cv.circle(r.x + 30.f, r.y + 32.f, 20, HEX8(0x00c2ff)); cv.circle(r.x + 30.f, r.y + 32.f, 12, RGBA8(255, 255, 255)); cv.circle(r.x + 30.f, r.y + 32.f, 6, HEX8(0x00c2ff));
        cv.text(r.x + 60, r.y + 18, "ROBOCAB", 4, HEX8(0x1b1b2f)); g_uv.robocab = uvOf(cv, r);
    }
    {
        Rect r = cv.alloc(256, 48); cv.fillR(r, HEX8(0xf2e8c9)); cv.textFit(r, r.y + 10, "HILL & BAY", 4, HEX8(0x7a1d1d), false); g_uv.cableSign = uvOf(cv, r);
    }
    {
        Rect r = cv.alloc(256, 48); cv.fillR(r, HEX8(0x111111)); cv.textFit(r, r.y + 12, "F  EMBARCADERO", 3, HEX8(0xffb000), false); g_uv.streetcarSign = uvOf(cv, r);
    }
    {
        Rect r = cv.alloc(64, 48); cv.fillR(r, HEX8(0xf2e8c9)); cv.textC(r, r.y + 10, "26", 4, HEX8(0x7a1d1d), false); g_uv.number26 = uvOf(cv, r);
    }
    {
        Rect r = cv.alloc(128, 128); cv.fillR(r, RGBA8(0, 0, 0, 0));
        cv.circle(r.x + 64.f, r.y + 64.f, 62, HEX8(0x2b2b2b)); cv.circle(r.x + 64.f, r.y + 64.f, 56, HEX8(0xfff6dc));
        for (int i = 0; i < 12; i++) { float a = TAU * i / 12; cv.line(r.x + 64 + std::cos(a) * 44, r.y + 64 + std::sin(a) * 44, r.x + 64 + std::cos(a) * 52, r.y + 64 + std::sin(a) * 52, 4, HEX8(0x222222)); }
        cv.line(r.x + 64.f, r.y + 64.f, r.x + 64.f + 26, r.y + 64.f - 14, 5, HEX8(0x111111)); cv.line(r.x + 64.f, r.y + 64.f, r.x + 64.f - 4, r.y + 64.f - 40, 3, HEX8(0x111111));
        g_uv.clock = uvOf(cv, r);
    }
    {
        Rect r = cv.alloc(256, 64); cv.fillR(r, HEX8(0x3d5a40)); cv.textFit(r, r.y + 16, "PIER 26", 5, HEX8(0xf2efe0), false); g_uv.pierSign = uvOf(cv, r);
    }
    {
        Rect r = cv.alloc(64, 64); cv.fillR(r, RGBA8(0, 0, 0, 0));
        for (int y = 0; y < 64; y++) for (int x = 0; x < 64; x++) { float dx = std::fabs(x - 31.5f), dy = std::fabs(y - 31.5f); if (std::max(dx, dy) < 30 && dx + dy < 42) cv.put(r.x + x, r.y + y, (std::max(dx, dy) < 27 && dx + dy < 38) ? HEX8(0xc8102e) : RGBA8(255, 255, 255)); }
        cv.text(r.x + 9, r.y + 26, "STOP", 2, RGBA8(255, 255, 255)); g_uv.stopSign = uvOf(cv, r);
    }
    const char* ss[4] = {"BAYFRONT ST", "FOG HILL AVE", "TECH ROW", "SOURDOUGH LN"};
    for (int i = 0; i < 4; i++) { Rect r = cv.alloc(256, 48); cv.fillR(r, HEX8(0x0b6e4f)); cv.fill(r.x + 3, r.y + 3, r.w - 6, r.h - 6, RGBA8(255, 255, 255, 40)); cv.textFit(r, r.y + 13, ss[i], 3, RGBA8(255, 255, 255), false); g_uv.streetSign[i] = uvOf(cv, r); }
    {
        Rect r = cv.alloc(128, 32); cv.fillR(r, RGBA8(0, 0, 0, 0)); cv.text(r.x + 6, r.y + 8, "SNACKBOT", 2, HEX8(0xff5e5b)); g_uv.botDecal = uvOf(cv, r);
    }
    {
        Rect r = cv.alloc(96, 128); cv.fillR(r, HEX8(0x1e1e1e)); cv.text(r.x + 8, r.y + 8, "TODAY", 2, RGBA8(255, 255, 255));
        const char* items[5] = {"MATCHA $7", "BOBA $8", "LOAF $12", "OAT+ $1", "WIFI: AI"};
        for (int i = 0; i < 5; i++) cv.text(r.x + 6, r.y + 32 + i * 18, items[i], 1, i == 4 ? HEX8(0x7CFC00) : RGBA8(240, 240, 240));
        g_uv.menuBoard = uvOf(cv, r);
    }
    return cvp;
}

// ---------------------------------------------------------------------------
//  Shaders (GLSL 330 core) — lighting, shadows, fog ("Karl"), water, post FX
// ---------------------------------------------------------------------------
static const char* GLSL_COMMON = R"GLSL(
uniform vec3 uSunDir; uniform vec3 uSunCol; uniform vec3 uCamPos; uniform float uTime; uniform vec3 uFogCol; uniform float uFogDen;
float hash12(vec2 p){ vec3 p3=fract(vec3(p.xyx)*0.1031); p3+=dot(p3,p3.yzx+33.33); return fract((p3.x+p3.y)*p3.z); }
float vnoise(vec2 p){ vec2 i=floor(p), f=fract(p); vec2 u=f*f*(3.0-2.0*f);
  return mix(mix(hash12(i),hash12(i+vec2(1,0)),u.x), mix(hash12(i+vec2(0,1)),hash12(i+vec2(1,1)),u.x), u.y); }
float fbm(vec2 p){ float s=0.0,a=0.5; for(int i=0;i<4;i++){ s+=a*vnoise(p); p=p*2.03+vec2(1.7,9.2); a*=0.5; } return s; }
vec3 skyCol(vec3 d){
  float y=d.y;
  vec3 zen=vec3(0.13,0.32,0.72), hor=vec3(0.80,0.83,0.87);
  vec3 c=mix(hor,zen,pow(clamp(y,0.0,1.0),0.42));
  if(y<0.0) c=mix(hor,vec3(0.48,0.53,0.58),clamp(-y*4.0,0.0,1.0));
  float sd=max(dot(d,uSunDir),0.0);
  c=mix(c,vec3(1.0,0.76,0.52),pow(sd,4.0)*0.45*(1.0-clamp(y*1.5,0.0,1.0)));
  c+=uSunCol*(pow(sd,12.0)*0.16+pow(sd,220.0)*0.8);
  c+=vec3(1.0,0.96,0.88)*smoothstep(0.9994,0.9998,sd)*6.0;
  if(y>0.0){ vec2 cp=d.xz/(y+0.12)*1.5+vec2(uTime*0.004,uTime*0.002); float cl=smoothstep(0.52,0.85,fbm(cp*1.3));
    c=mix(c,vec3(1.0,0.97,0.94)*(0.92+0.3*sd),cl*0.55*clamp(y*3.0,0.0,1.0)); }
  return c;
}
vec3 applyFog(vec3 col, vec3 p){
  vec3 v=p-uCamPos; float d=length(v); vec3 dir=v/max(d,0.001);
  float n=fbm(p.xz*0.010+vec2(uTime*0.018,uTime*0.03));
  float bay=smoothstep(-50.0,-240.0,p.z);
  float hf=exp(-max(p.y+1.0,0.0)*0.02);
  float den=uFogDen*(0.45+1.1*n)*(0.55+1.9*bay)*hf;
  float f=1.0-exp(-d*den);
  float sd=max(dot(dir,uSunDir),0.0);
  vec3 fc=uFogCol+vec3(1.0,0.8,0.55)*pow(sd,6.0)*0.25;
  return mix(col,fc,clamp(f,0.0,0.985));
}
vec3 tonemap(vec3 c){ c=max(c,vec3(0.0)); c=(c*(2.51*c+0.03))/(c*(2.43*c+0.59)+0.14); return pow(clamp(c,0.0,1.0),vec3(1.0/2.2)); }
)GLSL";

static const char* MAIN_VS = R"GLSL(
layout(location=0) in vec3 aPos; layout(location=1) in vec3 aNrm; layout(location=2) in vec4 aCol; layout(location=3) in vec2 aUV; layout(location=4) in float aMat;
uniform mat4 uVP; uniform mat4 uLightVP; uniform vec4 uClip;
out vec3 vPos; out vec3 vN; out vec4 vCol; out vec2 vUV; out float vMat; out vec4 vLP;
void main(){ vPos=aPos; vN=aNrm; vCol=aCol; vUV=aUV; vMat=aMat; vLP=uLightVP*vec4(aPos,1.0);
  gl_ClipDistance[0]=dot(vec4(aPos,1.0),uClip); gl_Position=uVP*vec4(aPos,1.0); }
)GLSL";

static const char* MAIN_FS = R"GLSL(
in vec3 vPos; in vec3 vN; in vec4 vCol; in vec2 vUV; in float vMat; in vec4 vLP;
uniform sampler2D uAtlas; uniform sampler2DShadow uShadow; uniform float uMirror;
out vec4 frag;
float shadowF(float ndl){
  vec3 p=vLP.xyz/vLP.w*0.5+0.5;
  if(p.x<0.0||p.x>1.0||p.y<0.0||p.y>1.0||p.z>1.0) return 1.0;
  float bias=0.0006+0.0022*(1.0-ndl);
  vec2 ts=1.0/vec2(textureSize(uShadow,0));
  float s=0.0;
  for(int x=-1;x<=1;x++) for(int y=-1;y<=1;y++) s+=texture(uShadow,vec3(p.xy+vec2(x,y)*ts*1.25,p.z-bias));
  return s/9.0;
}
void main(){
  int m=int(vMat+0.5);
  vec3 n=normalize(vN); bool ff=gl_FrontFacing; if(uMirror>0.5) ff=!ff; if(!ff) n=-n;
  vec3 P=vPos; vec3 V=normalize(uCamPos-P);
  vec3 base=pow(max(vCol.rgb,vec3(0.0)),vec3(2.2));
  float alpha=vCol.a, spec=0.12, shin=20.0, refl=0.0;
  vec2 wuv = abs(n.y)>0.7 ? P.xz : (abs(n.x)>abs(n.z) ? vec2(P.z,P.y) : vec2(P.x,P.y));
  if(m==1){ vec4 t=texture(uAtlas,vUV); base*=pow(t.rgb,vec3(2.2)); alpha*=t.a; if(alpha<0.3) discard; }
  else if(m==2){ vec2 b=wuv*vec2(4.5,9.0); float row=floor(b.y); b.x+=mod(row,2.0)*0.5; vec2 f=fract(b); vec2 id=floor(b);
     float mort=max(1.0-smoothstep(0.0,0.07,min(f.x,1.0-f.x)),1.0-smoothstep(0.0,0.12,min(f.y,1.0-f.y)));
     float h=hash12(id); base*=mix(0.78,1.15,h)*(0.92+0.16*vnoise(P.xz*6.0+P.y));
     base=mix(base,vec3(0.36,0.34,0.31),mort*0.8); spec=0.05; }
  else if(m==3){ float nn=vnoise(wuv*8.0)*0.5+vnoise(wuv*41.0)*0.5; base*=0.72+0.5*nn;
     float cr=1.0-smoothstep(0.0,0.015,abs(vnoise(wuv*0.35)-0.5)); base*=1.0-cr*0.35; spec=0.08; shin=8.0; }
  else if(m==4){ vec2 g=fract(wuv/1.5); float j=max(1.0-smoothstep(0.0,0.012,min(g.x,1.0-g.x)),1.0-smoothstep(0.0,0.012,min(g.y,1.0-g.y)));
     base*=0.86+0.18*vnoise(wuv*4.0)+0.08*vnoise(wuv*37.0); base*=1.0-0.3*j; spec=0.1; }
  else if(m==5){ float gr=vnoise(vec2((P.x+P.z)*0.9,P.y*22.0+(P.x-P.z)*3.0)); float pl=step(0.93,fract((P.x+P.z)*1.2)); base*=(0.78+0.4*gr)*(1.0-0.3*pl); spec=0.08; }
  else if(m==6){
     vec3 r=reflect(-V,n); vec3 sk=skyCol(r);
     vec2 cell=floor(vec2(P.x+P.z,P.y)*vec2(0.7,0.35)); float lit=step(0.74,hash12(cell));
     vec3 inside=mix(vec3(0.02,0.025,0.03),vec3(1.0,0.72,0.42)*0.7,lit);
     float fr=0.15+0.85*pow(1.0-max(dot(n,V),0.0),4.0);
     vec3 c=mix(inside,sk*0.85,fr)*mix(vec3(1.0),base,0.35);
     c+=uSunCol*pow(max(dot(reflect(-uSunDir,n),V),0.0),120.0)*1.5;
     frag=vec4(tonemap(applyFog(c,P)),1.0); return; }
  else if(m==7){ vec3 c=base*3.0; frag=vec4(tonemap(applyFog(c,P)),alpha); return; }
  else if(m==8){ base*=0.72+0.55*vnoise(P.xz*3.0+P.y*2.0); spec=0.03; }
  else if(m==9){
     vec2 rp=P.xz*3.0; float rt=uTime*1.5;
     vec3 pn=normalize(vec3(sin(rp.x*3.1+rt)*0.03+(vnoise(rp*4.0+rt)-0.5)*0.06,1.0,cos(rp.y*2.7-rt)*0.03+(vnoise(rp*4.0-rt)-0.5)*0.06));
     vec3 r=reflect(-V,pn); vec3 sk=skyCol(r);
     float fr=0.3+0.7*pow(1.0-max(dot(pn,V),0.0),3.0);
     vec3 c=mix(vec3(0.03,0.035,0.04),sk*0.95,fr)+uSunCol*pow(max(dot(r,uSunDir),0.0),300.0)*4.0;
     frag=vec4(tonemap(applyFog(c,P)),1.0); return; }
  else if(m==10){ spec=0.9; shin=60.0; refl=0.35; }
  else if(m==11){ float l=fract(P.y/0.17); base*=0.84+0.16*smoothstep(0.0,0.18,l); spec=0.06; }
  else if(m==12){ base*=0.8+0.25*hash12(floor(wuv*45.0))+0.1*vnoise(wuv*3.0); spec=0.25; shin=40.0; }
  else if(m==13){ vec2 rp=P.xz*4.0; float w=sin(rp.x+uTime*3.0)*sin(rp.y*1.3-uTime*2.0); vec3 pn=normalize(vec3(w*0.1,1.0,w*0.08));
     vec3 r=reflect(-V,pn); vec3 c=mix(vec3(0.05,0.25,0.3),skyCol(r),0.5)+uSunCol*pow(max(dot(r,uSunDir),0.0),200.0)*3.0;
     frag=vec4(tonemap(applyFog(c,P)),0.9); return; }
  vec3 L=uSunDir; float ndl=max(dot(n,L),0.0);
  float sh=(ndl>0.0)?shadowF(ndl):0.0;
  vec3 H=normalize(L+V);
  float sp=pow(max(dot(n,H),0.0),shin)*spec*sh*ndl*(shin+8.0)/25.0;
  vec3 amb=mix(vec3(0.33,0.30,0.27),vec3(0.40,0.50,0.66),n.y*0.5+0.5)*0.85;
  vec3 c=base*(amb+uSunCol*ndl*sh)+uSunCol*sp;
  if(refl>0.0) c=mix(c,skyCol(reflect(-V,n))*base*1.2,refl);
  c=applyFog(c,P);
  frag=vec4(tonemap(c),alpha);
}
)GLSL";

static const char* SHADOW_VS = R"GLSL(
layout(location=0) in vec3 aPos; uniform mat4 uVP;
void main(){ gl_Position=uVP*vec4(aPos,1.0); }
)GLSL";
static const char* SHADOW_FS = R"GLSL(
out vec4 frag; void main(){ frag=vec4(1.0); }
)GLSL";

static const char* FS_TRI_VS = R"GLSL(
out vec2 vUV;
void main(){ vec2 p=vec2((gl_VertexID==1)?3.0:-1.0,(gl_VertexID==2)?3.0:-1.0); vUV=p*0.5+0.5; gl_Position=vec4(p,0.99999,1.0); }
)GLSL";

static const char* SKY_FS = R"GLSL(
in vec2 vUV; uniform mat4 uInvVP; out vec4 frag;
void main(){
  vec2 ndc=vUV*2.0-1.0;
  vec4 a=uInvVP*vec4(ndc,-1.0,1.0), b=uInvVP*vec4(ndc,1.0,1.0);
  vec3 d=normalize(b.xyz/b.w-a.xyz/a.w);
  vec3 c=skyCol(d);
  float hz=exp(-max(d.y,0.0)*9.0)*0.75;
  c=mix(c,uFogCol+vec3(1.0,0.8,0.55)*pow(max(dot(d,uSunDir),0.0),6.0)*0.25,hz*clamp(uFogDen*450.0,0.3,1.0));
  frag=vec4(tonemap(c),1.0);
}
)GLSL";

static const char* WAVE_GLSL = R"GLSL(
float waveH(vec2 p,float t){
  float h=0.0;
  h+=0.30*sin(dot(p,vec2(0.07,0.05))+t*1.05);
  h+=0.20*sin(dot(p,vec2(-0.05,0.10))*1.3+t*1.45);
  h+=0.10*sin(dot(p,vec2(0.16,-0.07))+t*2.1);
  h+=0.05*sin(dot(p,vec2(0.31,0.24))+t*2.9);
  return h;
}
)GLSL";

static const char* WATER_VS = R"GLSL(
layout(location=0) in vec3 aPos; uniform mat4 uVP; out vec3 vPos;
void main(){ vec3 p=aPos; float fade=clamp((-p.z-72.0)/6.0,0.0,1.0); p.y+=waveH(p.xz,uTime)*fade; vPos=p; gl_Position=uVP*vec4(p,1.0); }
)GLSL";

static const char* WATER_FS = R"GLSL(
in vec3 vPos; uniform sampler2D uRefl; uniform vec2 uScreen; out vec4 frag;
void main(){
  vec2 p=vPos.xz; float e=0.6;
  float h0=waveH(p,uTime), hx=waveH(p+vec2(e,0.0),uTime), hz=waveH(p+vec2(0.0,e),uTime);
  vec3 n=normalize(vec3(h0-hx,e,h0-hz));
  vec2 rp=p*0.35; float t=uTime;
  vec2 rip=vec2(vnoise(rp*3.0+vec2(t*0.6,t*0.3))-0.5,vnoise(rp*3.0+vec2(-t*0.4,t*0.5)+17.0)-0.5)*0.35
          +vec2(vnoise(rp*11.0+t)-0.5,vnoise(rp*11.0-t+5.0)-0.5)*0.15;
  n=normalize(n+vec3(rip.x,0.0,rip.y));
  vec3 V=normalize(uCamPos-vPos); float d=length(uCamPos-vPos);
  float fr=0.03+0.97*pow(1.0-max(dot(n,V),0.0),5.0);
  vec2 suv=gl_FragCoord.xy/uScreen+n.xz*0.035*clamp(30.0/d,0.15,1.0);
  vec3 rc=pow(texture(uRefl,clamp(suv,0.001,0.999)).rgb,vec3(2.2));
  vec3 deep=vec3(0.015,0.07,0.09)+vec3(0.02,0.08,0.07)*max(n.y,0.0);
  vec3 c=mix(deep,rc*1.05,clamp(fr*1.1+0.14,0.0,1.0));
  c+=uSunCol*pow(max(dot(reflect(-V,n),uSunDir),0.0),220.0)*3.5;
  float foam=smoothstep(-75.0,-72.4,vPos.z)*smoothstep(0.45,0.75,vnoise(p*0.9+t*0.5));
  c=mix(c,vec3(0.85),foam*0.6);
  c=applyFog(c,vPos);
  frag=vec4(tonemap(c),1.0);
}
)GLSL";

static const char* PART_VS = R"GLSL(
layout(location=0) in vec3 aPos; layout(location=2) in vec4 aCol; layout(location=3) in vec2 aUV; layout(location=4) in float aMat;
uniform mat4 uVP; out vec4 vCol; out vec2 vUV; out float vMode; out vec3 vPos;
void main(){ vCol=aCol; vUV=aUV; vMode=aMat; vPos=aPos; gl_Position=uVP*vec4(aPos,1.0); }
)GLSL";
static const char* PART_FS = R"GLSL(
in vec4 vCol; in vec2 vUV; in float vMode; in vec3 vPos; out vec4 frag;
void main(){
  float r=length(vUV);
  if(vMode<0.5){ float a=smoothstep(1.0,0.15,r)*vCol.a; if(a<0.004) discard;
     vec3 c=pow(vCol.rgb,vec3(2.2)); c=applyFog(c,vPos); frag=vec4(tonemap(c),a); }
  else if(vMode<1.5){
     vec2 q=vUV*vec2(3.0,1.0)+vec2(uTime*0.03,0.0)+vCol.rg*10.0;
     float n=fbm(q*1.5+vec2(0.0,uTime*0.01));
     float edge=(1.0-smoothstep(0.45,1.0,abs(vUV.x)))*(1.0-smoothstep(0.15,1.0,abs(vUV.y)));
     float a=smoothstep(0.35,0.8,n)*edge*vCol.a; if(a<0.004) discard;
     vec3 c=uFogCol*1.06+uSunCol*0.05; frag=vec4(tonemap(c),a); }
  else { float a=smoothstep(1.0,0.0,r); vec3 c=pow(vCol.rgb,vec3(2.2))*3.0*a*vCol.a; frag=vec4(tonemap(c),1.0); }
}
)GLSL";

static const char* HUD_VS = R"GLSL(
layout(location=0) in vec3 aPos; layout(location=2) in vec4 aCol; uniform mat4 uVP; out vec4 vCol;
void main(){ vCol=aCol; gl_Position=uVP*vec4(aPos,1.0); }
)GLSL";
static const char* HUD_FS = R"GLSL(
in vec4 vCol; out vec4 frag; void main(){ frag=vCol; }
)GLSL";

static const char* POST_FS = R"GLSL(
in vec2 vUV; uniform sampler2D uScene; uniform float uReplay; uniform float uTime; uniform vec2 uRes; uniform float uSpeedFx; out vec4 frag;
float h21(vec2 p){ return fract(sin(dot(p,vec2(12.9898,78.233)))*43758.5453); }
void main(){
  vec2 uv=vUV;
  if(uReplay>0.5){
    float aspect=uRes.x/uRes.y; float ta=4.0/3.0; float w=ta/aspect;
    float x=(uv.x-0.5)/w;
    if(abs(x)>0.5){ frag=vec4(0.0,0.0,0.0,1.0); return; }
    vec2 p=vec2(x*2.0*ta,(uv.y-0.5)*2.0);
    float r=length(p); float k=0.42; float sc=1.0/(1.0+k);
    vec3 col;
    for(int i=0;i<3;i++){
      float kk=k*(1.0+0.035*float(i-1));
      vec2 s=p*(1.0+kk*r*r)*sc;
      vec2 suv=vec2(s.x/aspect*0.5+0.5,s.y*0.5+0.5);
      float inb=step(0.0,suv.x)*step(suv.x,1.0)*step(0.0,suv.y)*step(suv.y,1.0);
      vec3 sm=texture(uScene,clamp(suv,0.0,1.0)).rgb*inb;
      if(i==0) col.r=sm.r; else if(i==1) col.g=sm.g; else col.b=sm.b;
    }
    float lum=dot(col,vec3(0.299,0.587,0.114));
    col=mix(vec3(lum),col,0.82);
    col=(col-0.5)*1.12+0.5+vec3(0.01,0.025,-0.01);
    float vig=smoothstep(1.95,1.15,r); col*=vig;
    col*=0.93+0.07*sin(gl_FragCoord.y*3.14159);
    col+=(h21(gl_FragCoord.xy+fract(uTime*7.0)*100.0)-0.5)*0.07;
    float roll=smoothstep(0.0,0.01,abs(fract(uv.y*0.5-uTime*0.11)-0.5)); col*=0.97+0.03*roll;
    frag=vec4(clamp(col,0.0,1.0),1.0); return;
  }
  vec3 col=texture(uScene,uv).rgb;
  if(uSpeedFx>0.01){
    vec2 dc=uv-0.5; vec3 acc=col; float wsum=1.0;
    for(int i=1;i<6;i++){ float t=float(i)*0.012*uSpeedFx; acc+=texture(uScene,uv-dc*t).rgb; wsum+=1.0; }
    float m=smoothstep(0.15,0.6,length(dc)); col=mix(col,acc/wsum,m);
  }
  float vg=smoothstep(1.2,0.35,length(uv-0.5)); col*=mix(0.82,1.0,vg);
  frag=vec4(col,1.0);
}
)GLSL";

// ---------------------------------------------------------------------------
//  GL helpers
// ---------------------------------------------------------------------------
static GLuint compileShader(GLenum type, const std::vector<const char*>& srcs, const char* tag) {
    GLuint s = glCreateShader(type);
    glShaderSource(s, (GLsizei)srcs.size(), srcs.data(), nullptr);
    glCompileShader(s);
    GLint ok = 0; glGetShaderiv(s, GL_COMPILE_STATUS, &ok);
    if (!ok) { char log[4096]; glGetShaderInfoLog(s, 4096, nullptr, log); fprintf(stderr, "Shader compile error (%s):\n%s\n", tag, log); }
    return s;
}
static GLuint makeProgram(const std::vector<const char*>& vs, const std::vector<const char*>& fs, const char* tag) {
    GLuint v = compileShader(GL_VERTEX_SHADER, vs, tag), f = compileShader(GL_FRAGMENT_SHADER, fs, tag);
    GLuint p = glCreateProgram(); glAttachShader(p, v); glAttachShader(p, f); glLinkProgram(p);
    GLint ok = 0; glGetProgramiv(p, GL_LINK_STATUS, &ok);
    if (!ok) { char log[4096]; glGetProgramInfoLog(p, 4096, nullptr, log); fprintf(stderr, "Program link error (%s):\n%s\n", tag, log); }
    glDeleteShader(v); glDeleteShader(f);
    return p;
}
static inline GLint U(GLuint p, const char* n) { return glGetUniformLocation(p, n); }
static inline void setM4(GLuint p, const char* n, const M4& m) { glUniformMatrix4fv(U(p, n), 1, GL_FALSE, m.m); }
static inline void setV3(GLuint p, const char* n, const V3& v) { glUniform3f(U(p, n), v.x, v.y, v.z); }

struct FBO { GLuint fb = 0, color = 0, depthRb = 0, depthTex = 0; int w = 0, h = 0; };

struct Renderer {
    GLuint progMain = 0, progShadow = 0, progSky = 0, progWater = 0, progPart = 0, progHud = 0, progPost = 0;
    GLuint atlasTex = 0, emptyVao = 0;
    FBO shadow, refl, msaa, resolve;
    int samples = 4;
    int shadowRes = 2048;
    void init() {
        const char* ver = "#version 330 core\n";
        progMain = makeProgram({ver, MAIN_VS}, {ver, GLSL_COMMON, MAIN_FS}, "main");
        progShadow = makeProgram({ver, SHADOW_VS}, {ver, SHADOW_FS}, "shadow");
        progSky = makeProgram({ver, FS_TRI_VS}, {ver, GLSL_COMMON, SKY_FS}, "sky");
        progWater = makeProgram({ver, GLSL_COMMON, WAVE_GLSL, WATER_VS}, {ver, GLSL_COMMON, WAVE_GLSL, WATER_FS}, "water");
        progPart = makeProgram({ver, PART_VS}, {ver, GLSL_COMMON, PART_FS}, "particles");
        progHud = makeProgram({ver, HUD_VS}, {ver, HUD_FS}, "hud");
        progPost = makeProgram({ver, FS_TRI_VS}, {ver, POST_FS}, "post");
        glGenVertexArrays(1, &emptyVao);
        // shadow map
        shadow.w = shadow.h = shadowRes;
        glGenTextures(1, &shadow.depthTex); glBindTexture(GL_TEXTURE_2D, shadow.depthTex);
        glTexImage2D(GL_TEXTURE_2D, 0, GL_DEPTH_COMPONENT24, shadowRes, shadowRes, 0, GL_DEPTH_COMPONENT, GL_FLOAT, nullptr);
        glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINEAR); glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_LINEAR);
        glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_CLAMP_TO_EDGE); glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_CLAMP_TO_EDGE);
        glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_COMPARE_MODE, GL_COMPARE_REF_TO_TEXTURE); glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_COMPARE_FUNC, GL_LEQUAL);
        glGenFramebuffers(1, &shadow.fb); glBindFramebuffer(GL_FRAMEBUFFER, shadow.fb);
        glFramebufferTexture2D(GL_FRAMEBUFFER, GL_DEPTH_ATTACHMENT, GL_TEXTURE_2D, shadow.depthTex, 0);
        glDrawBuffer(0); glReadBuffer(0);
        if (glCheckFramebufferStatus(GL_FRAMEBUFFER) != GL_FRAMEBUFFER_COMPLETE) fprintf(stderr, "shadow FBO incomplete\n");
        glBindFramebuffer(GL_FRAMEBUFFER, 0);
    }
    void makeColorFBO(FBO& f, int w, int h, int msaaSamples) {
        if (f.fb) { glDeleteFramebuffers(1, &f.fb); f.fb = 0; }
        if (f.color) { glDeleteTextures(1, &f.color); f.color = 0; }
        if (f.depthRb) { glDeleteRenderbuffers(1, &f.depthRb); f.depthRb = 0; }
        static GLuint colorRbStore[4] = {0, 0, 0, 0}; (void)colorRbStore;
        f.w = w; f.h = h;
        glGenFramebuffers(1, &f.fb); glBindFramebuffer(GL_FRAMEBUFFER, f.fb);
        if (msaaSamples > 0) {
            GLuint crb; glGenRenderbuffers(1, &crb); glBindRenderbuffer(GL_RENDERBUFFER, crb);
            glRenderbufferStorageMultisample(GL_RENDERBUFFER, msaaSamples, GL_RGBA8, w, h);
            glFramebufferRenderbuffer(GL_FRAMEBUFFER, GL_COLOR_ATTACHMENT0, GL_RENDERBUFFER, crb);
            f.color = 0; f.depthTex = crb; // store color RB id in depthTex slot for deletion bookkeeping
            glGenRenderbuffers(1, &f.depthRb); glBindRenderbuffer(GL_RENDERBUFFER, f.depthRb);
            glRenderbufferStorageMultisample(GL_RENDERBUFFER, msaaSamples, GL_DEPTH_COMPONENT24, w, h);
        } else {
            glGenTextures(1, &f.color); glBindTexture(GL_TEXTURE_2D, f.color);
            glTexImage2D(GL_TEXTURE_2D, 0, GL_RGBA8, w, h, 0, GL_RGBA, GL_UNSIGNED_BYTE, nullptr);
            glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINEAR); glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_LINEAR);
            glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_CLAMP_TO_EDGE); glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_CLAMP_TO_EDGE);
            glFramebufferTexture2D(GL_FRAMEBUFFER, GL_COLOR_ATTACHMENT0, GL_TEXTURE_2D, f.color, 0);
            glGenRenderbuffers(1, &f.depthRb); glBindRenderbuffer(GL_RENDERBUFFER, f.depthRb);
            glRenderbufferStorage(GL_RENDERBUFFER, GL_DEPTH_COMPONENT24, w, h);
        }
        glFramebufferRenderbuffer(GL_FRAMEBUFFER, GL_DEPTH_ATTACHMENT, GL_RENDERBUFFER, f.depthRb);
        GLenum st = glCheckFramebufferStatus(GL_FRAMEBUFFER);
        if (st != GL_FRAMEBUFFER_COMPLETE) fprintf(stderr, "FBO incomplete (%dx%d, samples %d): 0x%x\n", w, h, msaaSamples, st);
        glBindFramebuffer(GL_FRAMEBUFFER, 0);
    }
    void resize(int w, int h) {
        if (msaa.depthTex) { glDeleteRenderbuffers(1, &msaa.depthTex); msaa.depthTex = 0; }
        makeColorFBO(resolve, w, h, 0);
        if (samples > 0) {
            makeColorFBO(msaa, w, h, samples);
            glBindFramebuffer(GL_FRAMEBUFFER, msaa.fb);
            if (glCheckFramebufferStatus(GL_FRAMEBUFFER) != GL_FRAMEBUFFER_COMPLETE) { samples = 0; fprintf(stderr, "MSAA disabled\n"); }
            glBindFramebuffer(GL_FRAMEBUFFER, 0);
        }
        makeColorFBO(refl, std::max(16, w / 2), std::max(16, h / 2), 0);
    }
    void uploadAtlas(const Canvas& cv) {
        glGenTextures(1, &atlasTex); glBindTexture(GL_TEXTURE_2D, atlasTex);
        glTexImage2D(GL_TEXTURE_2D, 0, GL_RGBA8, cv.W, cv.H, 0, GL_RGBA, GL_UNSIGNED_BYTE, cv.px.data());
        glGenerateMipmap(GL_TEXTURE_2D);
        glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINEAR_MIPMAP_LINEAR); glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_LINEAR);
        glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_CLAMP_TO_EDGE); glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_CLAMP_TO_EDGE);
        glTexParameterf(GL_TEXTURE_2D, GL_TEXTURE_MAX_ANISOTROPY, 8.f);
        glGetError(); // anisotropy may be unsupported; ignore error
    }
};
static Renderer g_r;

// ---------------------------------------------------------------------------
//  WORLD LAYOUT: terrain, collision volumes, rails, gaps
//    +Y up.  Bay to the north (-Z).  Embarcadero plaza z in [-72, 8].
//    Waterfront road z in [8,24].  Steep hill street runs up +Z along x = 0.
// ---------------------------------------------------------------------------
static const float PL = 0.15f;           // sidewalk / plaza height above road
static const float WATER_Y = -1.6f;
static const float SEAWALL_Z = -72.f;
static const float CROSS_C[3] = {97.f, 179.f, 252.f};
static const float PIT_X0 = 6.f, PIT_X1 = 12.f, PIT_Z0 = -30.f, PIT_Z1 = -14.f, PIT_D = 1.2f;
static const float WORLD_XMAX = 97.f, WORLD_ZMAX = 258.5f;

static float g_hill[1400];
static void initHill() {
    struct S { float z0, z1, s; } segs[3] = {{26, 88, 0.17f}, {106, 170, 0.21f}, {188, 244, 0.16f}};
    float h = 0; g_hill[0] = 0;
    for (int i = 1; i < 1400; i++) {
        float z = i * 0.25f - 0.125f, s = 0;
        for (auto& g : segs) s += g.s * smoothstepf(g.z0 - 3, g.z0 + 3, z) * (1 - smoothstepf(g.z1 - 3, g.z1 + 3, z));
        h += s * 0.25f; g_hill[i] = h;
    }
}
static float hillH(float z) { if (z <= 0) return 0; float f = z / 0.25f; int i = (int)f; if (i >= 1398) return g_hill[1398]; return lerpf(g_hill[i], g_hill[i + 1], f - i); }
static float hillS(float z) { if (z <= 0) return 0; float f = z / 0.25f; int i = (int)f; if (i >= 1398) return 0; return (g_hill[i + 1] - g_hill[i]) / 0.25f; }

static bool isRoad(float x, float z) {
    if (z >= 8 && z < 24) return true;
    if (z >= 24 && std::fabs(x) < 7) return true;
    for (float c : CROSS_C) if (std::fabs(z - c) < 7) return true;
    return false;
}
static bool inPit(float x, float z) { return x > PIT_X0 && x < PIT_X1 && z > PIT_Z0 && z < PIT_Z1; }

static float terrainH(float x, float z, float* gx = nullptr, float* gz = nullptr) {
    float h, sx = 0, sz = 0;
    if (z < SEAWALL_Z) h = -6.f;
    else {
        h = hillH(z); sz = hillS(z);
        if (!isRoad(x, z)) h += PL;
        if (inPit(x, z)) {
            float fl = PL - PIT_D;
            if (z < PIT_Z0 + 3) { h = fl + PIT_D * (PIT_Z0 + 3 - z) / 3.f; sz = -PIT_D / 3.f; }
            else if (z > PIT_Z1 - 3) { h = fl + PIT_D * (z - (PIT_Z1 - 3)) / 3.f; sz = PIT_D / 3.f; }
            else { h = fl; sz = 0; }
        }
    }
    if (gx) *gx = sx;
    if (gz) *gz = sz;
    return h;
}

// Solid: axis-aligned block with a (possibly sloped) planar top
struct Solid { float x0, x1, z0, z1, yb, ya, sx, sz; int kind; bool noLand; };
enum SolidKind { SK_GENERIC = 0, SK_STAIRS, SK_BANK, SK_LEDGE, SK_BENCH, SK_CAR, SK_HYDRANT, SK_BUILDING, SK_RAILWALL, SK_PLANTER, SK_QPDECK };
static std::vector<Solid> g_solids;
static inline float solidTop(const Solid& s, float x, float z) { return s.ya + s.sx * (x - s.x0) + s.sz * (z - s.z0); }
static int addSolid(float x0, float x1, float z0, float z1, float yb, float ya, float sx = 0, float sz = 0, int kind = SK_GENERIC, bool noLand = false) {
    g_solids.push_back({std::min(x0, x1), std::max(x0, x1), std::min(z0, z1), std::max(z0, z1), yb, ya, sx, sz, kind, noLand});
    return (int)g_solids.size() - 1;
}

// Quarter pipe: circular transition. dir: 0 rises toward +x, 1 toward -x, 2 toward +z, 3 toward -z
struct QPipe { float x0, x1, z0, z1; int dir; float R, yb, dlen, deck; };
static std::vector<QPipe> g_qps;
static float qpProfile(const QPipe& q, float d, float* slope) {
    if (d <= q.dlen) { float s = std::sqrt(std::max(q.R * q.R - d * d, 1e-4f)); if (slope) *slope = d / s; return q.yb + q.R - s; }
    if (slope) *slope = 0;
    return q.yb + q.R - std::sqrt(q.R * q.R - q.dlen * q.dlen);
}
static bool qpLocal(const QPipe& q, float x, float z, float& d) {
    if (x < q.x0 || x > q.x1 || z < q.z0 || z > q.z1) return false;
    switch (q.dir) { case 0: d = x - q.x0; break; case 1: d = q.x1 - x; break; case 2: d = z - q.z0; break; default: d = q.z1 - z; }
    return true;
}
static void qpGrad(const QPipe& q, float slope, float& gx, float& gz) {
    gx = gz = 0;
    switch (q.dir) { case 0: gx = slope; break; case 1: gx = -slope; break; case 2: gz = slope; break; default: gz = -slope; }
}
static V3 qpInto(const QPipe& q) { switch (q.dir) { case 0: return V3(1, 0, 0); case 1: return V3(-1, 0, 0); case 2: return V3(0, 0, 1); default: return V3(0, 0, -1); } }
static void addQP(float startX, float startZ, int dir, float width, float R, float yb) {
    QPipe q; q.dir = dir; q.R = R; q.yb = yb; q.dlen = R * std::sin(80.f * PI / 180.f); q.deck = 1.6f;
    float L = q.dlen + q.deck;
    if (dir == 0) { q.x0 = startX; q.x1 = startX + L; q.z0 = startZ - width / 2; q.z1 = startZ + width / 2; }
    else if (dir == 1) { q.x1 = startX; q.x0 = startX - L; q.z0 = startZ - width / 2; q.z1 = startZ + width / 2; }
    else if (dir == 2) { q.z0 = startZ; q.z1 = startZ + L; q.x0 = startX - width / 2; q.x1 = startX + width / 2; }
    else { q.z1 = startZ; q.z0 = startZ - L; q.x0 = startX - width / 2; q.x1 = startX + width / 2; }
    g_qps.push_back(q);
}

// Dynamic boxes (vehicles, bots) refreshed every sim step
struct DynBox { V3 c; float yaw, hl, hw, top; V3 vel; float yawRate; int owner; bool landable; };
static std::vector<DynBox> g_dyn;
static inline bool dynLocal(const DynBox& b, float x, float z, float pad, float* lx = nullptr, float* lz = nullptr) {
    float dx = x - b.c.x, dz = z - b.c.z, c = std::cos(b.yaw), s = std::sin(b.yaw);
    float a = dx * c + dz * s, bb = -dx * s + dz * c;
    if (lx) *lx = a;
    if (lz) *lz = bb;
    return std::fabs(a) < b.hl + pad && std::fabs(bb) < b.hw + pad;
}

struct Surf { float h = 0, gx = 0, gz = 0; int kind = 0, id = -1; };
enum { SURF_TERRAIN = 0, SURF_SOLID = 1, SURF_QP = 2, SURF_DYN = 3 };

static bool outOfBounds(float x, float z) { return std::fabs(x) > WORLD_XMAX || z > WORLD_ZMAX; }

static Surf groundAt(float x, float z, float yRef) {
    Surf best; best.h = terrainH(x, z, &best.gx, &best.gz); best.kind = SURF_TERRAIN;
    bool ok = best.h <= yRef;
    auto consider = [&](float h, float gx, float gz, int kind, int id) {
        if (h <= yRef && (!ok || h > best.h)) { best.h = h; best.gx = gx; best.gz = gz; best.kind = kind; best.id = id; ok = true; }
    };
    for (size_t i = 0; i < g_solids.size(); i++) {
        const Solid& s = g_solids[i];
        if (s.noLand || x < s.x0 || x > s.x1 || z < s.z0 || z > s.z1) continue;
        consider(solidTop(s, x, z), s.sx, s.sz, SURF_SOLID, (int)i);
    }
    for (size_t i = 0; i < g_qps.size(); i++) {
        float d; if (!qpLocal(g_qps[i], x, z, d)) continue;
        float sl; float h = qpProfile(g_qps[i], d, &sl); float gx, gz; qpGrad(g_qps[i], sl, gx, gz);
        consider(h, gx, gz, SURF_QP, (int)i);
    }
    for (size_t i = 0; i < g_dyn.size(); i++) {
        if (!g_dyn[i].landable || !dynLocal(g_dyn[i], x, z, 0)) continue;
        consider(g_dyn[i].top, 0, 0, SURF_DYN, (int)i);
    }
    return best;
}
// true if something rises above y+step at (x,z) and reaches into the body volume
static bool blockedAt(float x, float z, float y, float step, int* what = nullptr) {
    if (what) *what = 0;
    if (outOfBounds(x, z)) return true;
    if (terrainH(x, z) > y + step) return true;
    for (const Solid& s : g_solids) {
        if (x < s.x0 || x > s.x1 || z < s.z0 || z > s.z1) continue;
        if (solidTop(s, x, z) > y + step && s.yb < y + 1.5f) { if (what) *what = 1 + s.kind; return true; }
    }
    for (const QPipe& q : g_qps) { float d; if (qpLocal(q, x, z, d) && qpProfile(q, d, nullptr) > y + step) return true; }
    for (size_t i = 0; i < g_dyn.size(); i++) {
        const DynBox& b = g_dyn[i];
        if (dynLocal(b, x, z, 0.25f) && b.top > y + step && b.c.y < y + 1.5f) { if (what) *what = 100 + (int)i; return true; }
    }
    return false;
}

// Rails (grindable polylines)
enum RailKind { RK_HANDRAIL = 0, RK_LEDGE, RK_CURB, RK_BENCH, RK_BAYRAIL, RK_COPING };
struct Rail { std::vector<V3> p; int kind; std::string name; float total; };
static std::vector<Rail> g_rails;
static int addRail(const std::vector<V3>& pts, int kind, const char* name) {
    Rail r; r.p = pts; r.kind = kind; r.name = name; r.total = 0;
    for (size_t i = 1; i < pts.size(); i++) r.total += len(pts[i] - pts[i - 1]);
    g_rails.push_back(r); return (int)g_rails.size() - 1;
}
struct RailHit { int rail = -1, seg = 0; float t = 0; V3 p; float score = 1e9f; };
static RailHit findRail(const V3& pos, float maxAbove, float maxBelow, float maxH) {
    RailHit best;
    for (size_t r = 0; r < g_rails.size(); r++) {
        const Rail& R = g_rails[r];
        for (size_t i = 0; i + 1 < R.p.size(); i++) {
            V3 a = R.p[i], b = R.p[i + 1], ab = b - a;
            float L2 = ab.x * ab.x + ab.z * ab.z; if (L2 < 1e-6f) continue;
            float t = clampf(((pos.x - a.x) * ab.x + (pos.z - a.z) * ab.z) / L2, 0.f, 1.f);
            V3 q = a + ab * t;
            float dh = std::sqrt((pos.x - q.x) * (pos.x - q.x) + (pos.z - q.z) * (pos.z - q.z));
            float dy = pos.y - q.y;
            if (dh < maxH && dy < maxAbove && dy > -maxBelow) {
                float sc = dh + std::fabs(dy) * 0.4f;
                if (sc < best.score) { best.score = sc; best.rail = (int)r; best.seg = (int)i; best.t = t; best.p = q; }
            }
        }
    }
    return best;
}

// Named gaps: take off in A, land in B (optionally reversed)
struct GapZone { const char* name; float ax0, ax1, az0, az1, aymin; float bx0, bx1, bz0, bz1; int pts; bool twoWay; };
static std::vector<GapZone> g_gaps;

// Static prop registries (shared with entity systems)
static std::vector<V3> g_hydrantPos, g_steamPos, g_lampHeads;
struct Puddle { V3 c; float r; float cool; };
static std::vector<Puddle> g_puddles;

// Spawn / teleport spots
struct Spot { const char* name; V3 p; float heading; };
static std::vector<Spot> g_spots;

// ---------------------------------------------------------------------------
//  WORLD MESH GENERATION (2026 San Francisco: plaza, hill, rowhouses, skyline)
// ---------------------------------------------------------------------------
struct Frame {
    V3 o, ax, ay, az;
    Frame() {}
    Frame(const V3& o_, const V3& outward) { o = o_; ay = V3(0, 1, 0); az = norm(outward); ax = cross(ay, az); }
    V3 P(float x, float y, float z) const { return o + ax * x + ay * y + az * z; }
    M4 mat() const { return m4basis(ax, ay, az, o); }
};
static void fbox(Mesh& M, const Frame& F, V3 mn, V3 mx, V4 c, float m) { M.box(F.mat() * m4trans((mn + mx) * 0.5f), (mx - mn) * 0.5f, c, m); }
static void fquad(Mesh& M, const Frame& F, float x0, float y0, float x1, float y1, float z, V4 c, float m) {
    M.quad(F.P(x0, y0, z), F.P(x1, y0, z), F.P(x1, y1, z), F.P(x0, y1, z), c, m);
}
static void fquadUV(Mesh& M, const Frame& F, float x0, float y0, float x1, float y1, float z, V4 c, const UVR& uv) {
    M.quadUV(F.P(x0, y0, z), F.P(x1, y0, z), F.P(x1, y1, z), F.P(x0, y1, z), c, M_TEX, uv.u0, uv.v0, uv.u1, uv.v1);
}
static void solidFromFrame(const Frame& F, V3 mn, V3 mx, int kind) {
    V3 a = F.P(mn.x, mn.y, mn.z), b = F.P(mx.x, mx.y, mx.z), c = F.P(mn.x, mn.y, mx.z), d = F.P(mx.x, mn.y, mn.z);
    float x0 = std::min({a.x, b.x, c.x, d.x}), x1 = std::max({a.x, b.x, c.x, d.x});
    float z0 = std::min({a.z, b.z, c.z, d.z}), z1 = std::max({a.z, b.z, c.z, d.z});
    addSolid(x0, x1, z0, z1, F.o.y + mn.y, F.o.y + mx.y, 0, 0, kind);
}
static void groundQuad(Mesh& M, float x0, float z0, float x1, float z1, float y, V4 c, float m) {
    M.quad(V3(x0, y, z0), V3(x0, y, z1), V3(x1, y, z1), V3(x1, y, z0), c, m);
}
static void slopedBlock(Mesh& W, float x0, float x1, float z0, float z1, float yb, float ya, float sx, float sz, V4 side, float ms, V4 top, float mt) {
    auto T = [&](float x, float z) { return ya + sx * (x - x0) + sz * (z - z0); };
    V3 t00(x0, T(x0, z0), z0), t10(x1, T(x1, z0), z0), t11(x1, T(x1, z1), z1), t01(x0, T(x0, z1), z1);
    W.quad(t00, t01, t11, t10, top, mt);
    W.quad(V3(x0, yb, z0), V3(x1, yb, z0), t10, t00, side, ms);
    W.quad(V3(x1, yb, z1), V3(x0, yb, z1), t01, t11, side, ms);
    W.quad(V3(x0, yb, z1), V3(x0, yb, z0), t00, t01, side, ms);
    W.quad(V3(x1, yb, z0), V3(x1, yb, z1), t11, t10, side, ms);
}

static const uint32_t HOUSE_COLS[] = {0xA8D8EA, 0xF6E7A1, 0xF4B6C2, 0xB8E0D2, 0xD5C6E0, 0xFFD3B6, 0x9AD1D4, 0xF9F3E3, 0xC3E8BD,
                                      0xE8A87C, 0x8FB9A8, 0xF2C57C, 0xB5C7ED, 0xE6B8A2, 0x7FB7BE, 0xF7D6E0, 0xD0E1A4};
static const uint32_t TRIM_COLS[] = {0xFFFFFF, 0xF5F0E6, 0x2E4057, 0x7B2D26, 0x3D5A40, 0xD4A373, 0x4A3B5C};
static const uint32_t ACCENT_COLS[] = {0xB23A48, 0x2E86AB, 0xF18F01, 0x3B1F2B, 0x1B998B, 0x6A4C93, 0xC73E1D};
#define NCOL(a) ((int)(sizeof(a) / sizeof(a[0])))

static void glassWin(Mesh& M, const V3& a, const V3& b, float y0, float y1, const V3& n, V4 trim, float t0 = 0.14f, float t1 = 0.86f) {
    V3 p0 = lerp3(a, b, t0), p1 = lerp3(a, b, t1);
    V3 e = norm(p1 - p0) * 0.1f;
    V3 o1 = n * 0.015f, o2 = n * 0.03f;
    M.quad(p0 - e + o1 + V3(0, y0 - 0.1f, 0), p1 + e + o1 + V3(0, y0 - 0.1f, 0), p1 + e + o1 + V3(0, y1 + 0.12f, 0), p0 - e + o1 + V3(0, y1 + 0.12f, 0), trim, M_PLAIN);
    M.quad(p0 + o2 + V3(0, y0, 0), p1 + o2 + V3(0, y0, 0), p1 + o2 + V3(0, y1, 0), p0 + o2 + V3(0, y1, 0), rgb(0.62f, 0.72f, 0.8f), M_GLASS);
    V3 mid = (p0 + p1) * 0.5f + n * 0.04f; V3 ex = norm(p1 - p0) * 0.03f;
    M.quad(mid - ex + V3(0, y0, 0), mid + ex + V3(0, y0, 0), mid + ex + V3(0, y1, 0), mid - ex + V3(0, y1, 0), trim, M_PLAIN);
    float ym = y0 + (y1 - y0) * 0.62f;
    M.quad(p0 + o2 * 1.3f + V3(0, ym, 0), p1 + o2 * 1.3f + V3(0, ym, 0), p1 + o2 * 1.3f + V3(0, ym + 0.05f, 0), p0 + o2 * 1.3f + V3(0, ym + 0.05f, 0), trim, M_PLAIN);
}
static void flatWindow(Mesh& M, const Frame& F, float cx, float y0, float w, float h, V4 trim, bool detail) {
    V3 a = F.P(cx - w / 2, 0, 0), b = F.P(cx + w / 2, 0, 0);
    a.y = b.y = F.o.y;
    glassWin(M, a, b, y0, y0 + h, F.az, trim, 0.f, 1.f);
    if (detail) {
        fbox(M, F, V3(cx - w / 2 - 0.15f, y0 - 0.16f, 0), V3(cx + w / 2 + 0.15f, y0 - 0.06f, 0.14f), trim, M_PLAIN);
        fbox(M, F, V3(cx - w / 2 - 0.18f, y0 + h + 0.1f, 0), V3(cx + w / 2 + 0.18f, y0 + h + 0.32f, 0.16f), trim, M_PLAIN);
    }
}

static void bayWindow(Mesh& M, const Frame& F, float cx, float y0, float y1, float hw, float depth, float inset, V4 body, V4 trim,
                      int floorsN, float firstY, float fh, bool boxy) {
    float ins = boxy ? 0.f : inset;
    V2 fp[4] = {V2(cx - hw, 0), V2(cx - hw + ins, depth), V2(cx + hw - ins, depth), V2(cx + hw, 0)};
    for (int i = 0; i < 3; i++) {
        V3 a = F.P(fp[i].x, 0, fp[i].y), b = F.P(fp[i + 1].x, 0, fp[i + 1].y);
        a.y = b.y = 0;
        V3 n = norm(cross(b - a, V3(0, 1, 0)));
        V3 base(0, F.o.y, 0);
        M.quad(a + base + V3(0, y0, 0), b + base + V3(0, y0, 0), b + base + V3(0, y1, 0), a + base + V3(0, y1, 0), body, M_SIDING);
        for (int f = 0; f < floorsN; f++) {
            float wy0 = F.o.y + firstY + f * fh + 0.75f, wy1 = wy0 + 1.75f;
            glassWin(M, a, b, wy0, wy1, n, trim);
        }
    }
    V3 c0 = F.P(fp[0].x, y1, fp[0].y), c1 = F.P(fp[1].x, y1, fp[1].y), c2 = F.P(fp[2].x, y1, fp[2].y), c3 = F.P(fp[3].x, y1, fp[3].y);
    M.quad(c0, c1, c2, c3, trim, M_PLAIN);
    V3 d0 = F.P(fp[0].x, y0, fp[0].y), d1 = F.P(fp[1].x, y0, fp[1].y), d2 = F.P(fp[2].x, y0, fp[2].y), d3 = F.P(fp[3].x, y0, fp[3].y);
    M.quad(d0, d1, d2, d3, trim, M_PLAIN);
    // cap cornice and corbel
    fbox(M, F, V3(cx - hw - 0.1f, y1, 0), V3(cx + hw + 0.1f, y1 + 0.22f, depth + 0.15f), trim, M_PLAIN);
    fbox(M, F, V3(cx - hw * 0.6f, y0 - 0.35f, 0), V3(cx + hw * 0.6f, y0, depth * 0.7f), trim, M_PLAIN);
}

static void buildRowhouse(Mesh& M, const Frame& F, float W, float D, int floors, int style, float drop, Rng& R, bool detail) {
    V4 body = hexc(HOUSE_COLS[R.i(NCOL(HOUSE_COLS))]);
    V4 trim = R.chance(0.65f) ? hexc(0xF7F3EA) : hexc(TRIM_COLS[R.i(NCOL(TRIM_COLS))]);
    V4 accent = hexc(ACCENT_COLS[R.i(NCOL(ACCENT_COLS))]);
    float gH = 3.0f, fh = 3.1f, Hb = gH + (floors - 1) * fh;
    fbox(M, F, V3(0, -drop - 0.6f, -D), V3(W, 0.3f, 0.04f), hexc(0x9C978E), M_CONCRETE);
    fbox(M, F, V3(0, 0.3f, -D), V3(W, Hb, 0), body, M_SIDING);
    // garage
    float gx0 = 0.5f, gx1 = std::min(3.1f, W * 0.48f);
    fquad(M, F, gx0, 0.3f, gx1, 2.55f, 0.02f, mulc(trim, 0.93f), M_PLAIN);
    if (detail) for (int i = 1; i < 4; i++) fquad(M, F, gx0 + 0.06f, 0.3f + i * 0.56f, gx1 - 0.06f, 0.33f + i * 0.56f, 0.03f, mulc(trim, 0.7f), M_PLAIN);
    fbox(M, F, V3(gx0 - 0.15f, 2.55f, 0), V3(gx1 + 0.15f, 2.75f, 0.12f), trim, M_PLAIN);
    // entry door + stoop
    float ex0 = W - 1.75f, ex1 = W - 0.65f;
    fquad(M, F, ex0, 1.0f, ex1, 3.0f, 0.02f, accent, M_PLAIN);
    fquad(M, F, ex0 + 0.15f, 2.45f, ex1 - 0.15f, 2.85f, 0.03f, rgb(0.6f, 0.7f, 0.8f), M_GLASS);
    fbox(M, F, V3(ex0 - 0.25f, 3.05f, 0), V3(ex1 + 0.25f, 3.25f, 0.6f), trim, M_PLAIN);
    for (int s = 0; s < 3; s++) fbox(M, F, V3(ex0 - 0.1f, 0.3f + s * 0.23f - 0.4f, 0), V3(ex1 + 0.1f, 0.3f + (s + 1) * 0.23f, 0.75f - s * 0.25f), hexc(0xB9B3A8), M_CONCRETE);
    solidFromFrame(F, V3(ex0 - 0.1f, -drop, 0), V3(ex1 + 0.1f, 1.0f, 0.75f), SK_GENERIC);
    // upper floors
    bool boxy = style == 2;
    float bayCx = W * 0.36f, bayHw = std::min(1.45f, W * 0.22f);
    if (floors > 1) bayWindow(M, F, bayCx, gH + 0.15f, Hb - 0.25f, bayHw, 0.75f, 0.5f, body, trim, floors - 1, gH, fh, boxy);
    for (int f = 1; f < floors; f++) flatWindow(M, F, W * 0.76f, gH + (f - 1) * fh + 0.75f, 1.05f, 1.8f, trim, detail);
    // cornice + brackets
    fbox(M, F, V3(-0.04f, Hb, -D), V3(W + 0.04f, Hb + 0.32f, 0.38f), trim, M_PLAIN);
    if (detail) {
        for (float x = 0.3f; x < W - 0.1f; x += W / 5.f) fbox(M, F, V3(x - 0.08f, Hb - 0.4f, 0), V3(x + 0.08f, Hb, 0.32f), trim, M_PLAIN);
        for (float x = 0.15f; x < W - 0.1f; x += 0.3f) fbox(M, F, V3(x, Hb - 0.12f, 0), V3(x + 0.14f, Hb, 0.14f), mulc(trim, 0.9f), M_PLAIN);
    }
    float roofY = Hb + 0.32f;
    if (style == 1) {
        float gh = W * 0.34f;
        M.tri(F.P(-0.04f, roofY, 0.38f), F.P(W + 0.04f, roofY, 0.38f), F.P(W * 0.5f, roofY + gh, 0.38f), body, M_SIDING);
        M.quad(F.P(-0.2f, roofY - 0.05f, 0.5f), F.P(W * 0.5f, roofY + gh + 0.12f, 0.5f), F.P(W * 0.5f, roofY + gh + 0.12f, -4.f), F.P(-0.2f, roofY - 0.05f, -4.f), hexc(0x4a4a52), M_PLAIN);
        M.quad(F.P(W + 0.2f, roofY - 0.05f, 0.5f), F.P(W * 0.5f, roofY + gh + 0.12f, 0.5f), F.P(W * 0.5f, roofY + gh + 0.12f, -4.f), F.P(W + 0.2f, roofY - 0.05f, -4.f), hexc(0x4a4a52), M_PLAIN);
        fquad(M, F, W * 0.5f - 0.45f, roofY + 0.35f, W * 0.5f + 0.45f, roofY + 0.35f + gh * 0.45f, 0.4f, rgb(0.6f, 0.7f, 0.8f), M_GLASS);
        M.tri(F.P(-0.04f, roofY, -4.f), F.P(W + 0.04f, roofY, -4.f), F.P(W * 0.5f, roofY + gh, -4.f), body, M_SIDING);
    } else {
        fbox(M, F, V3(0, roofY, 0.0f), V3(W, roofY + 0.6f, 0.25f), body, M_SIDING);
        fbox(M, F, V3(-0.04f, roofY + 0.6f, -0.02f), V3(W + 0.04f, roofY + 0.75f, 0.32f), trim, M_PLAIN);
    }
    if (R.chance(0.35f)) fbox(M, F, V3(W * 0.2f, roofY, -D + 1.f), V3(W * 0.2f + 0.7f, roofY + 1.4f, -D + 1.7f), hexc(0x8a5a44), M_BRICK);
    if (R.chance(0.4f)) { // rooftop solar (it's 2026)
        for (int k = 0; k < 3; k++) {
            float z0 = -D + 1.5f + k * 2.2f;
            M.quad(F.P(0.6f, roofY + 0.1f, z0), F.P(W - 0.6f, roofY + 0.1f, z0), F.P(W - 0.6f, roofY + 0.7f, z0 + 1.6f), F.P(0.6f, roofY + 0.7f, z0 + 1.6f), hexc(0x1d2b53), M_GLASS);
        }
    }
}

static void buildShop(Mesh& M, const Frame& F, float W, float D, int floors, float drop, int signIdx, int awningIdx, Rng& R, bool brick) {
    V4 body = brick ? hexc(0xA4553D) : hexc(HOUSE_COLS[R.i(NCOL(HOUSE_COLS))]);
    V4 trim = hexc(R.chance(0.5f) ? 0xEDE6D6 : 0x2B2D42);
    float gH = 4.2f, fh = 3.4f, Hb = gH + (floors - 1) * fh;
    fbox(M, F, V3(0, -drop - 0.6f, -D), V3(W, 0.15f, 0.05f), hexc(0x8f8a82), M_CONCRETE);
    fbox(M, F, V3(0, 0.15f, -D), V3(W, Hb, 0), body, brick ? M_BRICK : M_PLAIN);
    // storefront
    fquad(M, F, 0.5f, 0.55f, W - 0.5f, 3.2f, 0.03f, rgb(0.7f, 0.78f, 0.82f), M_GLASS);
    fbox(M, F, V3(0.4f, 0.15f, 0), V3(W - 0.4f, 0.55f, 0.08f), trim, M_PLAIN);
    for (float x = 0.5f; x <= W - 0.4f; x += (W - 1.0f) / 4.f) fbox(M, F, V3(x - 0.05f, 0.55f, 0), V3(x + 0.05f, 3.2f, 0.07f), trim, M_PLAIN);
    fbox(M, F, V3(0.3f, 3.2f, 0), V3(W - 0.3f, 3.32f, 0.1f), trim, M_PLAIN);
    if (signIdx >= 0) fquadUV(M, F, 0.6f, 3.35f, W - 0.6f, 4.1f, 0.06f, rgb(1, 1, 1), g_uv.cafeSign[signIdx % g_uv.nCafe]);
    else fquad(M, F, 0.6f, 3.4f, W - 0.6f, 4.05f, 0.04f, mulc(trim, 0.9f), M_PLAIN);
    if (awningIdx >= 0) {
        const UVR& u = g_uv.awning[awningIdx % 4];
        M.quadUV(F.P(0.4f, 2.7f, 1.6f), F.P(W - 0.4f, 2.7f, 1.6f), F.P(W - 0.4f, 3.3f, 0.02f), F.P(0.4f, 3.3f, 0.02f), rgb(1, 1, 1), M_TEX, u.u0, u.v0, u.u1, u.v1);
        M.quadUV(F.P(0.4f, 2.45f, 1.62f), F.P(W - 0.4f, 2.45f, 1.62f), F.P(W - 0.4f, 2.7f, 1.62f), F.P(0.4f, 2.7f, 1.62f), rgb(1, 1, 1), M_TEX, u.u0, u.v0, u.u1, u.v0 + (u.v1 - u.v0) * 0.3f);
        M.tri(F.P(0.4f, 2.7f, 1.6f), F.P(0.4f, 3.3f, 0.02f), F.P(0.4f, 2.7f, 0.02f), hexc(0xdddddd), M_PLAIN);
        M.tri(F.P(W - 0.4f, 2.7f, 1.6f), F.P(W - 0.4f, 3.3f, 0.02f), F.P(W - 0.4f, 2.7f, 0.02f), hexc(0xdddddd), M_PLAIN);
    }
    // posters near the door
    if (R.chance(0.7f)) {
        float px = R.r(0.3f, std::max(0.4f, W - 1.2f));
        fquadUV(M, F, px, 0.9f, px + 0.6f, 1.8f, 0.05f, rgb(1, 1, 1), g_uv.poster[R.i(g_uv.nPosters)]);
    }
    for (int f = 1; f < floors; f++) {
        float y0 = gH + (f - 1) * fh + 0.8f;
        int nw = std::max(2, (int)(W / 2.4f));
        for (int i = 0; i < nw; i++) flatWindow(M, F, (i + 0.5f) * W / nw, y0, 1.2f, 1.9f, trim, true);
    }
    fbox(M, F, V3(-0.05f, Hb, -D), V3(W + 0.05f, Hb + 0.4f, 0.3f), trim, M_PLAIN);
    fbox(M, F, V3(0, Hb + 0.4f, 0), V3(W, Hb + 1.0f, 0.2f), body, brick ? M_BRICK : M_PLAIN);
}

static void addBillboard(Mesh& W, const V3& base, const V3& facing, float w, float h, float lift, const UVR& uv) {
    Frame F(base, facing);
    // legs + catwalk
    for (int i = 0; i < 2; i++) { float x = (i == 0 ? -w * 0.32f : w * 0.32f); W.limb(F.P(x, 0, -0.4f), F.P(x, lift + 0.2f, -0.4f), 0.16f, 0.14f, hexc(0x555a60), M_METAL, 8, false); }
    fbox(W, F, V3(-w / 2 - 0.3f, lift - 0.25f, -0.35f), V3(w / 2 + 0.3f, lift, 0.45f), hexc(0x40444a), M_METAL);
    fbox(W, F, V3(-w / 2 - 0.15f, lift - 0.1f, -0.3f), V3(w / 2 + 0.15f, lift + h + 0.1f, -0.05f), hexc(0x2a2d31), M_PLAIN);
    fquadUV(W, F, -w / 2, lift, w / 2, lift + h, 0.0f, rgb(1, 1, 1), uv);
    for (int i = 0; i < 3; i++) {
        float x = -w / 3 + i * w / 3;
        W.limb(F.P(x, lift - 0.1f, 0.3f), F.P(x, lift - 0.1f, 1.0f), 0.04f, 0.04f, hexc(0x333333), M_METAL, 6, false);
        fbox(W, F, V3(x - 0.2f, lift - 0.2f, 0.9f), V3(x + 0.2f, lift - 0.05f, 1.1f), hexc(0xfff4d6), M_EMIT);
    }
}

static void addLamp(Mesh& W, float x, float z, float y, bool ornate) {
    V4 green = hexc(0x1f3d2b);
    W.cyl(m4trans(V3(x, y, z)), 0.2f, 0.16f, 0.7f, 10, green, M_METAL);
    W.cyl(m4trans(V3(x, y + 0.7f, z)), 0.09f, 0.07f, 3.9f, 8, green, M_METAL);
    if (ornate) {
        W.cyl(m4trans(V3(x, y + 4.6f, z)), 0.22f, 0.26f, 0.15f, 8, green, M_METAL);
        W.cyl(m4trans(V3(x, y + 4.75f, z)), 0.2f, 0.24f, 0.7f, 8, hexc(0xfff1c9), M_EMIT);
        W.cyl(m4trans(V3(x, y + 5.45f, z)), 0.3f, 0.02f, 0.4f, 8, green, M_METAL);
        g_lampHeads.push_back(V3(x, y + 5.1f, z));
    } else {
        W.limb(V3(x, y + 4.5f, z), V3(x + 0.0f, y + 4.9f, z), 0.07f, 0.06f, green, M_METAL, 6);
        W.cyl(m4trans(V3(x, y + 4.9f, z)), 0.28f, 0.1f, 0.3f, 8, green, M_METAL);
        W.cyl(m4trans(V3(x, y + 4.75f, z)), 0.18f, 0.24f, 0.18f, 8, hexc(0xfff1c9), M_EMIT);
        g_lampHeads.push_back(V3(x, y + 4.8f, z));
    }
    addSolid(x - 0.15f, x + 0.15f, z - 0.15f, z + 0.15f, y, y + 5.f, 0, 0, SK_GENERIC);
}

static void addPalm(Mesh& W, float x, float z, float y, Rng& R) {
    W.cyl(m4trans(V3(x, y, z)), 0.95f, 0.9f, 0.45f, 14, hexc(0xb8b2a6), M_CONCRETE);
    W.cyl(m4trans(V3(x, y + 0.44f, z)), 0.85f, 0.85f, 0.02f, 14, hexc(0x5b4a32), M_GRASS);
    addSolid(x - 0.85f, x + 0.85f, z - 0.85f, z + 0.85f, y, y + 0.45f, 0, 0, SK_PLANTER);
    float H = R.r(8.5f, 11.f); V3 lean(R.r(-0.6f, 0.6f), 0, R.r(-0.6f, 0.6f));
    V3 prev(x, y + 0.45f, z);
    int segs = 10;
    for (int i = 1; i <= segs; i++) {
        float t = (float)i / segs;
        V3 p = V3(x, y + 0.45f, z) + V3(0, H * t, 0) + lean * (t * t);
        W.limb(prev, p, 0.36f - 0.12f * t + 0.04f * ((i % 2) ? 1.f : 0.f), 0.34f - 0.12f * t, hexc(0x8b6f4e), M_PLAIN, 8, false);
        prev = p;
    }
    V3 top = prev;
    W.ball(top, 0.55f, hexc(0x6b5a3a), M_PLAIN, 8, 5);
    int nf = 14;
    for (int f = 0; f < nf; f++) {
        float a = TAU * f / nf + R.r(-0.1f, 0.1f);
        float droop = R.r(0.6f, 1.2f);
        V3 dir(std::cos(a), 0, std::sin(a)); V3 side = cross(dir, V3(0, 1, 0));
        V3 p0 = top;
        float L = R.r(3.6f, 4.6f);
        for (int s = 0; s < 6; s++) {
            float t0 = s / 6.f, t1 = (s + 1) / 6.f;
            V3 a0 = top + dir * (L * t0) + V3(0, 0.9f * t0 - droop * t0 * t0 * 2.2f, 0);
            V3 a1 = top + dir * (L * t1) + V3(0, 0.9f * t1 - droop * t1 * t1 * 2.2f, 0);
            float w0 = 0.65f * std::sin(PI * std::min(1.f, t0 * 1.15f + 0.05f)), w1 = 0.65f * std::sin(PI * std::min(1.f, t1 * 1.15f + 0.05f));
            V4 g = mixc(hexc(0x3f7d3a), hexc(0x6b9b3f), t0);
            W.quad(a0 - side * w0 + V3(0, -0.12f * w0, 0), a1 - side * w1 + V3(0, -0.12f * w1, 0), a1, a0, g, M_GRASS);
            W.quad(a0, a1, a1 + side * w1 + V3(0, -0.12f * w1, 0), a0 + side * w0 + V3(0, -0.12f * w0, 0), mulc(g, 0.9f), M_GRASS);
            (void)p0;
        }
    }
}

static void addTree(Mesh& W, float x, float z, float y, Rng& R) {
    W.cyl(m4trans(V3(x, y - 0.01f, z)), 0.6f, 0.6f, 0.03f, 8, hexc(0x4a3b2a), M_PLAIN);
    float H = R.r(2.2f, 3.0f);
    W.limb(V3(x, y, z), V3(x, y + H, z), 0.13f, 0.09f, hexc(0x6e5a44), M_PLAIN, 7, false);
    for (int i = 0; i < 4; i++) {
        V3 c(x + R.r(-0.7f, 0.7f), y + H + R.r(0.2f, 1.2f), z + R.r(-0.7f, 0.7f));
        W.ellipsoid(m4trans(c), V3(R.r(0.9f, 1.4f), R.r(0.8f, 1.1f), R.r(0.9f, 1.4f)), mixc(hexc(0x3e7b3a), hexc(0x77a64a), R.f()), M_GRASS, 9, 6);
    }
    addSolid(x - 0.15f, x + 0.15f, z - 0.15f, z + 0.15f, y, y + 4.f, 0, 0, SK_GENERIC);
}

void buildCarMesh(Mesh& M, V4 body, int style) {
    // local: +x forward, +y up, +z right side, origin on the ground at center
    float L = (style == 1) ? 3.9f : 4.6f, Wd = 1.84f, hw = Wd / 2;
    V4 dark = hexc(0x1b1d22), glass = rgb(0.25f, 0.32f, 0.38f);
    M.box(m4trans(V3(0, 0.62f, 0)), V3(L / 2, 0.3f, hw), body, M_METAL);
    M.box(m4trans(V3(L / 2 - 0.05f, 0.45f, 0)), V3(0.1f, 0.14f, hw * 0.98f), dark, M_PLAIN);
    M.box(m4trans(V3(-L / 2 + 0.05f, 0.45f, 0)), V3(0.1f, 0.14f, hw * 0.98f), dark, M_PLAIN);
    float cb0 = -L * 0.32f, cb1 = (style == 2) ? L * 0.26f : L * 0.2f, ct0 = cb0 + 0.35f, ct1 = cb1 - 0.55f;
    if (style == 1) { cb0 = -L * 0.45f; ct0 = -L * 0.42f; }
    float yb = 0.92f, yt = (style == 2) ? 1.52f : 1.42f, zb = hw * 0.95f, zt = hw * 0.78f;
    V3 b0(cb0, yb, -zb), b1(cb1, yb, -zb), b2(cb1, yb, zb), b3(cb0, yb, zb);
    V3 t0(ct0, yt, -zt), t1(ct1, yt, -zt), t2(ct1, yt, zt), t3(ct0, yt, zt);
    M.quad(b1, b2, t2, t1, glass, M_GLASS);
    M.quad(b3, b0, t0, t3, glass, M_GLASS);
    M.quad(b0, b1, t1, t0, glass, M_GLASS);
    M.quad(b2, b3, t3, t2, glass, M_GLASS);
    M.quad(t0, t1, t2, t3, body, M_METAL);
    // pillars
    M.limb((b1 + b2) * 0.5f + V3(0, 0, -zb), t1, 0.04f, 0.04f, body, M_METAL, 4);
    M.limb((b1 + b2) * 0.5f + V3(0, 0, zb), t2, 0.04f, 0.04f, body, M_METAL, 4);
    // wheels
    for (int i = 0; i < 4; i++) {
        float wx = (i < 2 ? 1 : -1) * L * 0.32f, wz = (i % 2 ? 1 : -1) * (hw - 0.12f);
        M.limb(V3(wx, 0.34f, wz - 0.13f), V3(wx, 0.34f, wz + 0.13f), 0.34f, 0.34f, dark, M_PLAIN, 12);
        M.limb(V3(wx, 0.34f, wz + (wz > 0 ? 0.13f : -0.13f)), V3(wx, 0.34f, wz + (wz > 0 ? 0.135f : -0.135f)), 0.2f, 0.2f, hexc(0xb0b4ba), M_METAL, 10);
    }
    // lights
    M.box(m4trans(V3(L / 2 + 0.01f, 0.72f, -hw + 0.3f)), V3(0.03f, 0.07f, 0.2f), hexc(0xfff8e0), M_EMIT);
    M.box(m4trans(V3(L / 2 + 0.01f, 0.72f, hw - 0.3f)), V3(0.03f, 0.07f, 0.2f), hexc(0xfff8e0), M_EMIT);
    M.box(m4trans(V3(-L / 2 - 0.01f, 0.74f, -hw + 0.28f)), V3(0.03f, 0.06f, 0.2f), hexc(0xff2020), M_EMIT);
    M.box(m4trans(V3(-L / 2 - 0.01f, 0.74f, hw - 0.28f)), V3(0.03f, 0.06f, 0.2f), hexc(0xff2020), M_EMIT);
    if (style == 2) {
        // robotaxi sensor suite: roof rack, corner lidars, cameras
        M.box(m4trans(V3((ct0 + ct1) * 0.5f, yt + 0.05f, 0)), V3(0.55f, 0.05f, 0.55f), hexc(0x222428), M_PLAIN);
        M.cyl(m4trans(V3((ct0 + ct1) * 0.5f, yt + 0.1f, 0)), 0.26f, 0.24f, 0.12f, 14, hexc(0x2a2c30), M_METAL);
        for (int i = 0; i < 4; i++) {
            float sx = (i < 2 ? 1 : -1) * (L / 2 - 0.25f), sz = (i % 2 ? 1 : -1) * (hw + 0.02f);
            M.cyl(m4trans(V3(sx, 0.9f, sz)), 0.07f, 0.07f, 0.16f, 8, hexc(0x111111), M_METAL);
        }
        M.box(m4trans(V3(cb1 - 0.15f, yt - 0.02f, 0)), V3(0.08f, 0.04f, 0.2f), hexc(0x111111), M_PLAIN);
    }
}

// ---------------------------------------------------------------------------
static void roadLineZ(Mesh& W, float x0, float x1, float za, float zb, V4 c, float dash, float mat = M_PLAIN, float yoff = 0.012f) {
    float step = dash > 0 ? dash : 2.f;
    for (float z = za; z < zb; z += (dash > 0 ? dash * 2 : step)) {
        float z1 = std::min(z + step, zb);
        W.quad(V3(x0, hillH(z) + yoff, z), V3(x0, hillH(z1) + yoff, z1), V3(x1, hillH(z1) + yoff, z1), V3(x1, hillH(z) + yoff, z), c, mat);
    }
}
static void roadLineX(Mesh& W, float z0, float z1, float xa, float xb, float y, V4 c, float dash, float mat = M_PLAIN) {
    for (float x = xa; x < xb; x += (dash > 0 ? dash * 2 : 4.f)) {
        float x1 = std::min(x + (dash > 0 ? dash : 4.f), xb);
        W.quad(V3(x, y, z0), V3(x, y, z1), V3(x1, y, z1), V3(x1, y, z0), c, mat);
    }
}

static void buildQPMesh(Mesh& W, const QPipe& q) {
    V4 conc = hexc(0xc4c0b8), side = hexc(0x9f9a91);
    auto P = [&](float d, float lat, float y) -> V3 {
        switch (q.dir) {
            case 0: return V3(q.x0 + d, y, lat);
            case 1: return V3(q.x1 - d, y, lat);
            case 2: return V3(lat, y, q.z0 + d);
            default: return V3(lat, y, q.z1 - d);
        }
    };
    float la, lb;
    if (q.dir <= 1) { la = q.z0; lb = q.z1; } else { la = q.x0; lb = q.x1; }
    int N = 16;
    for (int i = 0; i < N; i++) {
        float d0 = q.dlen * i / N, d1 = q.dlen * (i + 1) / N;
        float y0 = qpProfile(q, d0, nullptr), y1 = qpProfile(q, d1, nullptr);
        W.quad(P(d0, la, y0), P(d0, lb, y0), P(d1, lb, y1), P(d1, la, y1), conc, M_CONCRETE);
        W.quad(P(d0, la, q.yb), P(d1, la, q.yb), P(d1, la, y1), P(d0, la, y0), side, M_CONCRETE);
        W.quad(P(d0, lb, q.yb), P(d1, lb, q.yb), P(d1, lb, y1), P(d0, lb, y0), side, M_CONCRETE);
    }
    float top = qpProfile(q, q.dlen, nullptr), dEnd = q.dlen + q.deck;
    W.quad(P(q.dlen, la, top), P(q.dlen, lb, top), P(dEnd, lb, top), P(dEnd, la, top), hexc(0x8a7a62), M_WOOD);
    W.quad(P(dEnd, la, q.yb), P(dEnd, lb, q.yb), P(dEnd, lb, top), P(dEnd, la, top), side, M_CONCRETE);
    W.quad(P(q.dlen, la, q.yb), P(dEnd, la, q.yb), P(dEnd, la, top), P(q.dlen, la, top), side, M_CONCRETE);
    W.quad(P(q.dlen, lb, q.yb), P(dEnd, lb, q.yb), P(dEnd, lb, top), P(q.dlen, lb, top), side, M_CONCRETE);
    W.limb(P(q.dlen, la, top + 0.01f), P(q.dlen, lb, top + 0.01f), 0.055f, 0.055f, hexc(0xd8dde3), M_METAL, 8);
    // deck railing
    W.limb(P(dEnd - 0.1f, la, top + 1.0f), P(dEnd - 0.1f, lb, top + 1.0f), 0.035f, 0.035f, hexc(0x666b70), M_METAL, 6);
    for (float l = la; l <= lb + 0.01f; l += (lb - la) / 4) W.limb(P(dEnd - 0.1f, l, top), P(dEnd - 0.1f, l, top + 1.0f), 0.03f, 0.03f, hexc(0x666b70), M_METAL, 6);
}

static void addHydrant(Mesh& W, float x, float z, float y) {
    V4 body = hexc(0xf1efe6), cap = hexc(0x2f6fd6);
    W.cyl(m4trans(V3(x, y, z)), 0.2f, 0.2f, 0.08f, 10, body, M_METAL);
    W.cyl(m4trans(V3(x, y + 0.08f, z)), 0.15f, 0.14f, 0.5f, 10, body, M_METAL);
    W.cyl(m4trans(V3(x, y + 0.58f, z)), 0.18f, 0.16f, 0.06f, 10, cap, M_METAL);
    W.ball(V3(x, y + 0.64f, z), 0.14f, cap, M_METAL, 10, 5);
    W.limb(V3(x - 0.24f, y + 0.4f, z), V3(x + 0.24f, y + 0.4f, z), 0.06f, 0.06f, body, M_METAL, 8);
    W.limb(V3(x, y + 0.4f, z), V3(x, y + 0.4f, z + 0.22f), 0.07f, 0.07f, cap, M_METAL, 8);
    g_hydrantPos.push_back(V3(x, y, z));
    addSolid(x - 0.22f, x + 0.22f, z - 0.22f, z + 0.22f, y, y + 0.72f, 0, 0, SK_HYDRANT);
}
static void addPuddle(Mesh& W, float x, float z, float r) {
    int N = 18; V3 c(x, terrainH(x, z) + 0.014f, z);
    for (int i = 0; i < N; i++) {
        float a0 = TAU * i / N, a1 = TAU * (i + 1) / N;
        float r0 = r * (0.75f + 0.35f * vnoise2(x + std::cos(a0) * 2, z + std::sin(a0) * 2)), r1 = r * (0.75f + 0.35f * vnoise2(x + std::cos(a1) * 2, z + std::sin(a1) * 2));
        if (i == N - 1) r1 = r * (0.75f + 0.35f * vnoise2(x + 2, z));
        V3 p0(x + std::cos(a0) * r0, 0, z + std::sin(a0) * r0 * 0.75f), p1(x + std::cos(a1) * r1, 0, z + std::sin(a1) * r1 * 0.75f);
        p0.y = terrainH(p0.x, p0.z) + 0.014f; p1.y = terrainH(p1.x, p1.z) + 0.014f;
        W.tri(c, p1, p0, rgb(0.2f, 0.2f, 0.22f), M_PUDDLE);
    }
    g_puddles.push_back({V3(x, c.y, z), r, 0});
}
static void addManhole(Mesh& W, float x, float z, bool steam) {
    float y = terrainH(x, z) + 0.01f;
    W.cyl(m4trans(V3(x, y - 0.005f, z)), 0.48f, 0.48f, 0.012f, 16, hexc(0x2b2b2b), M_METAL);
    for (int i = 1; i <= 3; i++) W.cyl(m4trans(V3(x, y + 0.006f, z)), 0.12f * i + 0.02f, 0.12f * i + 0.02f, 0.004f, 16, hexc(0x3c3c3c), M_METAL, false);
    if (steam) g_steamPos.push_back(V3(x, y, z));
}
static void addGrate(Mesh& W, float x, float z, bool steam) {
    float y = terrainH(x, z) + 0.008f;
    W.aabb(V3(x - 0.7f, y - 0.01f, z - 0.45f), V3(x + 0.7f, y + 0.005f, z + 0.45f), hexc(0x1e1e1e), M_METAL);
    for (int i = 0; i < 9; i++) W.aabb(V3(x - 0.66f + i * 0.155f, y, z - 0.42f), V3(x - 0.62f + i * 0.155f, y + 0.012f, z + 0.42f), hexc(0x4a4a4a), M_METAL);
    if (steam) g_steamPos.push_back(V3(x, y, z));
}
static void addStreetSign(Mesh& W, float x, float z, float y, int a, int b) {
    W.cyl(m4trans(V3(x, y, z)), 0.05f, 0.05f, 3.4f, 6, hexc(0x707478), M_METAL);
    Frame F1(V3(x, y + 3.0f, z), V3(0, 0, 1)), F2(V3(x, y + 3.32f, z), V3(1, 0, 0));
    fquadUV(W, F1, -0.9f, 0, 0.9f, 0.3f, 0.03f, rgb(1, 1, 1), g_uv.streetSign[a]);
    fquadUV(W, F1, 0.9f, 0, -0.9f, 0.3f, -0.03f, rgb(1, 1, 1), g_uv.streetSign[a]);
    fquadUV(W, F2, -0.9f, 0, 0.9f, 0.3f, 0.03f, rgb(1, 1, 1), g_uv.streetSign[b]);
    fquadUV(W, F2, 0.9f, 0, -0.9f, 0.3f, -0.03f, rgb(1, 1, 1), g_uv.streetSign[b]);
}

static void buildHandrail(Mesh& W, const std::vector<V3>& pts, const std::vector<float>& postXs, std::function<float(float)> baseY, float zc) {
    V4 steel = hexc(0xb9c0c8);
    for (size_t i = 0; i + 1 < pts.size(); i++) W.limb(pts[i], pts[i + 1], 0.045f, 0.045f, steel, M_METAL, 8);
    for (size_t i = 0; i < pts.size(); i++) W.ball(pts[i], 0.05f, steel, M_METAL, 8, 4);
    for (float x : postXs) {
        // rail height at x
        float ry = pts[0].y;
        for (size_t i = 0; i + 1 < pts.size(); i++) {
            float xa = pts[i].x, xb = pts[i + 1].x;
            if ((x - xa) * (x - xb) <= 0 && std::fabs(xb - xa) > 1e-4f) { ry = lerpf(pts[i].y, pts[i + 1].y, (x - xa) / (xb - xa)); break; }
        }
        W.limb(V3(x, baseY(x) - 0.05f, zc), V3(x, ry, zc), 0.04f, 0.04f, steel, M_METAL, 8);
    }
}

static void buildSkyline(Mesh& W) {
    Rng R(777u);
    // East Bay hills silhouette
    for (float x = -7000; x < 7000; x += 160) {
        float x1 = x + 160, h0 = 150 + 300 * fbm2(x * 0.0005f, 3.1f), h1 = 150 + 300 * fbm2(x1 * 0.0005f, 3.1f);
        W.quad(V3(x, -5, -5200), V3(x1, -5, -5200), V3(x1, h1, -5400), V3(x, h0, -5400), hexc(0x6d7b82), M_PLAIN);
    }
    // ---- Bay Bridge (suspension spans + central anchorage)
    V3 S(380, 0, -76), D = norm(V3(0.5f, 0, -0.866f)), Sd = cross(D, V3(0, 1, 0));
    V4 bgray = hexc(0x9aa3ab), dgray = hexc(0x6d747b);
    float total = 2700;
    auto deckH = [&](float t) { return t < 350 ? lerpf(12, 58, smooth01(t / 350)) : 58.f; };
    for (float t = 0; t < total; t += 40) {
        float t1 = t + 40; V3 a = S + D * t, b = S + D * t1; a.y = deckH(t); b.y = deckH(t1);
        V3 w = Sd * 16; V3 th(0, -6, 0);
        W.quad(a - w, b - w, b + w, a + w, dgray, M_PLAIN);
        W.quad(a - w + th, b - w + th, b - w, a - w, bgray, M_METAL);
        W.quad(a + w + th, b + w + th, b + w, a + w, bgray, M_METAL);
        W.quad(a - w + th, b - w + th, b + w + th, a + w + th, dgray, M_PLAIN);
        if (t < 350 && fmodf(t, 80) < 1) { V3 p = S + D * t; W.box(m4trans(V3(p.x, (deckH(t) - 8) * 0.5f - 4, p.z)), V3(5, (deckH(t) + 2) * 0.5f, 12), dgray, M_CONCRETE); }
    }
    struct Sup { float t, y; int type; };
    Sup sups[] = {{350, 70, 0}, {650, 168, 1}, {1150, 168, 1}, {1450, 100, 2}, {1750, 168, 1}, {2250, 168, 1}, {2550, 70, 0}};
    int NS = 7;
    for (int i = 0; i < NS; i++) {
        V3 p = S + D * sups[i].t;
        if (sups[i].type == 1) {
            for (int s = -1; s <= 1; s += 2) {
                V3 q = p + Sd * (15.f * s);
                W.box(m4basis(D, V3(0, 1, 0), Sd, V3(q.x, 82, q.z)), V3(3.5f, 86, 3.5f), bgray, M_METAL);
            }
            for (float y : {50.f, 100.f, 135.f, 165.f}) W.box(m4basis(D, V3(0, 1, 0), Sd, V3(p.x, y, p.z)), V3(2.5f, 2.5f, 17), bgray, M_METAL);
            W.box(m4basis(D, V3(0, 1, 0), Sd, V3(p.x, 20, p.z)), V3(12, 30, 22), dgray, M_CONCRETE);
        } else if (sups[i].type == 2) {
            W.box(m4basis(D, V3(0, 1, 0), Sd, V3(p.x, 45, p.z)), V3(35, 57, 22), hexc(0xa49f96), M_CONCRETE);
        } else {
            W.box(m4basis(D, V3(0, 1, 0), Sd, V3(p.x, 30, p.z)), V3(12, 42, 18), dgray, M_CONCRETE);
        }
    }
    for (int i = 0; i + 1 < NS; i++) {
        float ta = sups[i].t, tb = sups[i + 1].t, ya = sups[i].y, yb = sups[i + 1].y;
        bool mainSpan = sups[i].type == 1 && sups[i + 1].type == 1;
        float sag = mainSpan ? (ya - 64) : 14.f;
        for (int s = -1; s <= 1; s += 2) {
            V3 prev;
            int N = 24;
            for (int k = 0; k <= N; k++) {
                float u = (float)k / N, t = lerpf(ta, tb, u);
                float y = mainSpan ? (64 + (ya - 64) * (2 * u - 1) * (2 * u - 1)) : (lerpf(ya, yb, u) - sag * 4 * u * (1 - u));
                V3 p = S + D * t + Sd * (15.f * s); p.y = y;
                if (k > 0) W.limb(prev, p, 1.3f, 1.3f, bgray, M_METAL, 6, false);
                if (k > 0 && k < N && (k % 2 == 0)) {
                    W.limb(p, V3(p.x, deckH(t), p.z), 0.35f, 0.35f, bgray, M_METAL, 4, false);
                    W.box(m4trans(p + V3(0, 1.5f, 0)), V3(1.2f, 1.2f, 1.2f), hexc(0xfff6e0), M_EMIT);
                }
                prev = p;
            }
        }
    }
    V3 isl = S + D * 2900; isl.y = -40;
    W.ellipsoid(m4trans(isl), V3(480, 150, 420), hexc(0x5d6e4a), M_GRASS, 18, 8);
    // ---- downtown towers (generic), incl. a slender pyramid & a tall rounded tower
    for (int i = 0; i < 34; i++) {
        float x = R.r(150, 650), z = R.r(70, 520);
        if (std::fabs(x - 300) < 70 && std::fabs(z - 230) < 70) continue;
        float h = R.r(45, 190), w = R.r(18, 34), d = R.r(18, 34), by = hillH(z) - 2;
        V4 c = mixc(hexc(0x7d8ea0), hexc(0xc9d4dc), R.f());
        W.aabb(V3(x - w / 2, by, z - d / 2), V3(x + w / 2, by + h, z + d / 2), c, R.chance(0.6f) ? M_GLASS : M_PLAIN);
        if (R.chance(0.5f)) W.aabb(V3(x - w / 3, by + h, z - d / 3), V3(x + w / 3, by + h + R.r(10, 40), z + d / 3), mulc(c, 0.9f), M_GLASS);
        if (R.chance(0.3f)) W.limb(V3(x, by + h, z), V3(x, by + h + 25, z), 0.6f, 0.3f, hexc(0x888888), M_METAL, 6);
    }
    {
        V3 c(430, hillH(140) - 2, 140);
        W.cyl(m4trans(c), 24, 22, 300, 20, hexc(0xbfc9d1), M_GLASS);
        W.ellipsoid(m4trans(c + V3(0, 300, 0)), V3(22, 18, 22), hexc(0xd8dde2), M_METAL, 16, 6);
    }
    {
        V3 c(300, hillH(230), 230); float hb = 26, H = 255; V3 apex = c + V3(0, H, 0);
        V4 pw = hexc(0xebe7df);
        V3 b0 = c + V3(-hb, 0, -hb), b1 = c + V3(hb, 0, -hb), b2 = c + V3(hb, 0, hb), b3 = c + V3(-hb, 0, hb);
        W.tri(b0, b1, apex, pw, M_PLAIN); W.tri(b1, b2, apex, mulc(pw, 0.95f), M_PLAIN); W.tri(b2, b3, apex, pw, M_PLAIN); W.tri(b3, b0, apex, mulc(pw, 0.95f), M_PLAIN);
        W.limb(apex - V3(0, 4, 0), apex + V3(0, 45, 0), 1.6f, 0.2f, pw, M_METAL, 8);
        for (int s = -1; s <= 1; s += 2) {
            float y0 = H * 0.6f, y1 = H * 0.82f;
            float wx = hb * (1 - y0 / H);
            W.aabb(c + V3(s * wx - 3, y0, -5), c + V3(s * (wx + 4) + 0.01f, y1, 5), pw, M_PLAIN);
        }
        for (int k = 1; k < 12; k++) { float y = H * k / 13.f, ww = hb * (1 - y / H); W.aabb(c + V3(-ww - 0.2f, y, -ww - 0.2f), c + V3(ww + 0.2f, y + 0.8f, ww + 0.2f), hexc(0x9fb2c0), M_GLASS); }
    }
    // ---- Sutro-style broadcast tower on a far hill
    {
        V3 hill(-1500, -30, 1900);
        W.ellipsoid(m4trans(hill), V3(950, 300, 900), hexc(0x6f7a52), M_GRASS, 20, 8);
        V3 base(-1500, 262, 1900); float H = 290;
        V4 red = hexc(0xd23b2f), white = hexc(0xf2f0ea);
        V3 legTop[3], legBot[3];
        for (int i = 0; i < 3; i++) { float a = TAU * i / 3 + 0.3f; legBot[i] = base + V3(std::cos(a) * 46, 0, std::sin(a) * 46); legTop[i] = base + V3(std::cos(a) * 12, H, std::sin(a) * 12); }
        for (int i = 0; i < 3; i++) {
            int segs = 10;
            for (int k = 0; k < segs; k++) W.limb(lerp3(legBot[i], legTop[i], (float)k / segs), lerp3(legBot[i], legTop[i], (float)(k + 1) / segs), 2.4f, 2.2f, (k % 2) ? white : red, M_PLAIN, 6, false);
            for (float h : {0.52f, 0.8f}) {
                V3 p = lerp3(legBot[i], legTop[i], h), q = lerp3(legBot[(i + 1) % 3], legTop[(i + 1) % 3], h);
                W.limb(p, q, 1.6f, 1.6f, red, M_PLAIN, 5, false);
                V3 out = norm(flat(p - base)); W.limb(p, p + out * 32.f, 1.8f, 1.8f, white, M_PLAIN, 5, false);
            }
            W.limb(legTop[i], legTop[i] + V3(0, 45, 0), 1.0f, 0.5f, (i % 2) ? red : white, M_PLAIN, 6);
        }
    }
}

static void buildWorld(Mesh& W) {
    Rng R(20261203u);
    V4 brick = hexc(0xB0604A), slab = hexc(0xCFC9BE), asphalt = hexc(0x3c3d41), side = hexc(0xC2BDB3), granite = hexc(0x8d8c88),
       curbC = hexc(0xb5b0a6), steel = hexc(0xc0c6cc), conc = hexc(0xc9c4ba), white = hexc(0xf2f2ee), yellow = hexc(0xf2c230);
    // ===== plaza & promenade ground
    groundQuad(W, -200, -50, 200, -30, PL, brick, M_BRICK);
    groundQuad(W, -200, -14, 200, 8, PL, brick, M_BRICK);
    groundQuad(W, -200, -30, PIT_X0, -14, PL, brick, M_BRICK);
    groundQuad(W, PIT_X1, -30, 200, -14, PL, brick, M_BRICK);
    groundQuad(W, -200, -51, 200, -50, PL + 0.004f, granite, M_GRANITE);
    groundQuad(W, -200, -72, 200, -51, PL, slab, M_CONCRETE);
    W.quad(V3(-200, PL, -72), V3(200, PL, -72), V3(200, -8, -72), V3(-200, -8, -72), hexc(0x8f8a80), M_CONCRETE);
    W.aabb(V3(-200, PL - 0.3f, -72.25f), V3(200, PL + 0.015f, -71.95f), granite, M_GRANITE);
    W.quad(V3(-200, 0, 8), V3(200, 0, 8), V3(200, PL, 8), V3(-200, PL, 8), curbC, M_CONCRETE);
    W.aabb(V3(-60, PL - 0.03f, 7.86f), V3(60, PL + 0.012f, 8.01f), steel, M_METAL);
    addRail({V3(-60, PL, 7.95f), V3(60, PL, 7.95f)}, RK_CURB, "WAXED CURB");
    groundQuad(W, -200, 8, 200, 24, 0, asphalt, M_ASPHALT);
    // ===== hill / street strips (z >= 24)
    {
        float xs[6] = {-200, -10.5f, -7, 7, 10.5f, 200};
        for (float z = 24; z < 350; z += 1) {
            float z1 = z + 1;
            bool rd[5], rdNext[5];
            for (int k = 0; k < 5; k++) { float xm = (xs[k] + xs[k + 1]) * 0.5f; rd[k] = isRoad(xm, z + 0.5f); rdNext[k] = isRoad(xm, z1 + 0.5f); }
            for (int k = 0; k < 5; k++) {
                float xa = xs[k], xb = xs[k + 1];
                float y0 = hillH(z) + (rd[k] ? 0 : PL), y1 = hillH(z1) + (rd[k] ? 0 : PL);
                W.quad(V3(xa, y0, z), V3(xa, y1, z1), V3(xb, y1, z1), V3(xb, y0, z), rd[k] ? asphalt : side, rd[k] ? M_ASPHALT : M_CONCRETE);
                if (rd[k] != rdNext[k] && z1 < 349) {
                    float yb = hillH(z1);
                    W.quad(V3(xa, yb, z1), V3(xb, yb, z1), V3(xb, yb + PL, z1), V3(xa, yb + PL, z1), curbC, M_CONCRETE);
                }
            }
            for (int k = 1; k < 5; k++) {
                if (rd[k - 1] != rd[k]) {
                    float x = xs[k];
                    W.quad(V3(x, hillH(z), z), V3(x, hillH(z1), z1), V3(x, hillH(z1) + PL, z1), V3(x, hillH(z) + PL, z), curbC, M_CONCRETE);
                }
            }
        }
        // z = 24 edge where south sidewalk starts
        W.quad(V3(-200, 0, 24), V3(-7, 0, 24), V3(-7, PL, 24), V3(-200, PL, 24), curbC, M_CONCRETE);
        W.quad(V3(7, 0, 24), V3(200, 0, 24), V3(200, PL, 24), V3(7, PL, 24), curbC, M_CONCRETE);
    }
    // ===== road markings
    roadLineX(W, 8.5f, 8.62f, -200, 200, 0.012f, white, 0);
    roadLineX(W, 23.38f, 23.5f, -200, -7, 0.012f, white, 0); roadLineX(W, 23.38f, 23.5f, 7, 200, 0.012f, white, 0);
    roadLineX(W, 14.25f, 14.37f, -200, 200, 0.012f, yellow, 0); roadLineX(W, 17.63f, 17.75f, -200, 200, 0.012f, yellow, 0);
    roadLineX(W, 15.22f, 15.34f, -200, 200, 0.02f, steel, 0, M_METAL); roadLineX(W, 16.66f, 16.78f, -200, 200, 0.02f, steel, 0, M_METAL);
    roadLineX(W, 11.0f, 11.1f, -200, 200, 0.012f, white, 1.5f); roadLineX(W, 20.9f, 21.0f, -200, 200, 0.012f, white, 1.5f);
    for (int s = -1; s <= 1; s += 2)
        for (float z = 9; z < 23.5f; z += 1.0f) W.quad(V3(s * 9.0f - 1.2f, 0.013f, z), V3(s * 9.0f - 1.2f, 0.013f, z + 0.5f), V3(s * 9.0f + 1.2f, 0.013f, z + 0.5f), V3(s * 9.0f + 1.2f, 0.013f, z), white, M_PLAIN);
    roadLineZ(W, -0.78f, -0.66f, 24, 262, steel, 0, M_METAL, 0.02f); roadLineZ(W, 0.66f, 0.78f, 24, 262, steel, 0, M_METAL, 0.02f);
    roadLineZ(W, -0.035f, 0.035f, 24, 262, hexc(0x111111), 0, M_PLAIN, 0.015f);
    float blocks[3][2] = {{30, 88}, {106, 170}, {188, 244}};
    for (auto& b : blocks) {
        for (int s = -1; s <= 1; s += 2) {
            roadLineZ(W, s * 1.6f - 0.06f, s * 1.6f + 0.06f, b[0], b[1], yellow, 0);
            roadLineZ(W, s * 5.0f - 0.05f, s * 5.0f + 0.05f, b[0], b[1], white, 0);
        }
    }
    auto crossZ = [&](float zc) { for (float x = -6.5f; x < 6.6f; x += 1.0f) roadLineZ(W, x, x + 0.5f, zc - 1.5f, zc + 1.5f, white, 0, M_PLAIN, 0.013f); };
    crossZ(26.0f); for (float c : {97.f, 179.f}) { crossZ(c - 8.5f); crossZ(c + 8.5f); }
    for (float c : CROSS_C) for (int s = -1; s <= 1; s += 2) for (float z = c - 6.5f; z < c + 6.6f; z += 1.0f)
        W.quad(V3(s * 8.75f - 1.2f, hillH(z) + 0.013f, z), V3(s * 8.75f - 1.2f, hillH(z) + 0.013f, z + 0.5f), V3(s * 8.75f + 1.2f, hillH(z) + 0.013f, z + 0.5f), V3(s * 8.75f + 1.2f, hillH(z) + 0.013f, z), white, M_PLAIN);
    // sidewalk curb rails on the hill
    for (auto& b : blocks) for (int s = -1; s <= 1; s += 2) {
        std::vector<V3> pts; for (float z = b[0] + 1; z <= b[1] - 1; z += 2) pts.push_back(V3(s * 7.02f, hillH(z) + PL, z));
        addRail(pts, RK_CURB, "CURB");
    }

    // ===== STAIR TERRACE (west): ramp up, terrace, 8-stair with kinked rail + hubba ledge
    V4 brickWall = hexc(0xA45A44);
    slopedBlock(W, -62, -38, -34, -14, PL - 0.01f, PL + 2.0f, 0, 0, brickWall, M_BRICK, conc, M_CONCRETE);
    addSolid(-62, -38, -34, -14, PL, PL + 2.0f, 0, 0, SK_GENERIC);
    slopedBlock(W, -62, -50, -42, -34, PL - 0.01f, PL + 2.0f, 0, 0, brickWall, M_BRICK, conc, M_CONCRETE);
    addSolid(-62, -50, -42, -34, PL, PL + 2.0f, 0, 0, SK_GENERIC);
    slopedBlock(W, -50, -28, -42, -34, PL - 0.01f, PL + 2.0f, -2.f / 22.f, 0, brickWall, M_BRICK, conc, M_CONCRETE);
    addSolid(-50, -28, -42, -34, PL, PL + 2.0f, -2.f / 22.f, 0, SK_BANK);
    slopedBlock(W, -50, -28, -42.6f, -42, PL - 0.01f, PL + 2.5f, -2.f / 22.f, 0, brickWall, M_BRICK, granite, M_GRANITE);
    addSolid(-50, -28, -42.6f, -42, PL, PL + 2.5f, -2.f / 22.f, 0, SK_LEDGE);
    addRail({V3(-50, PL + 2.5f, -42.05f), V3(-28, PL + 0.5f, -42.05f)}, RK_LEDGE, "RAMP LEDGE");
    addRail({V3(-50, PL + 2.5f, -42.55f), V3(-28, PL + 0.5f, -42.55f)}, RK_LEDGE, "RAMP LEDGE");
    for (int k = 1; k <= 7; k++) W.aabb2(V3(-38.f + (k - 1), PL - 0.01f, -30), V3(-38.f + k, PL + 2.0f - 0.25f * k, -18), conc, M_CONCRETE, conc, M_CONCRETE);
    for (int k = 0; k <= 7; k++) W.aabb(V3(-38.f + k - 0.02f, PL + 2.0f - 0.25f * (k + 1) + 0.24f, -29.9f), V3(-38.f + k + 0.06f, PL + 2.0f - 0.25f * k + 0.005f, -18.1f), hexc(0xd9b84a), M_METAL);
    addSolid(-38, -30, -30, -18, PL, PL + 2.0f, -0.25f, 0, SK_STAIRS);
    slopedBlock(W, -38, -30, -31, -30, PL - 0.01f, PL + 2.6f, -0.25f, 0, brickWall, M_BRICK, granite, M_GRANITE);
    addSolid(-38, -30, -31, -30, PL, PL + 2.6f, -0.25f, 0, SK_LEDGE);
    addRail({V3(-38, PL + 2.6f, -30.05f), V3(-30, PL + 0.6f, -30.05f)}, RK_LEDGE, "HUBBA");
    addRail({V3(-38, PL + 2.6f, -30.95f), V3(-30, PL + 0.6f, -30.95f)}, RK_LEDGE, "HUBBA");
    auto stairBase = [&](float x) { if (x <= -38) return PL + 2.0f; if (x >= -30) return PL; float k = std::ceil(x + 38.f); return PL + 2.0f - 0.25f * k; };
    {
        std::vector<V3> kink = {V3(-41, PL + 2.0f + 0.85f, -24), V3(-38, PL + 2.0f + 0.85f, -24), V3(-30, PL + 0.85f, -24), V3(-27, PL + 0.85f, -24)};
        buildHandrail(W, kink, {-40.8f, -38.2f, -34.5f, -30.5f, -27.2f}, stairBase, -24);
        addRail(kink, RK_HANDRAIL, "KINK RAIL");
        std::vector<V3> nr = {V3(-38, PL + 2.0f + 0.85f, -18.4f), V3(-30, PL + 0.85f, -18.4f), V3(-28.6f, PL + 0.85f, -18.4f)};
        buildHandrail(W, nr, {-37.8f, -34.f, -30.3f, -28.8f}, stairBase, -18.4f);
        addRail(nr, RK_HANDRAIL, "STAIR RAIL");
    }
    for (int i = 0; i < 2; i++) {
        float px = -58.f + i * 12.f;
        W.aabb2(V3(px - 1.2f, PL + 2.0f, -16.5f), V3(px + 1.2f, PL + 2.55f, -15.0f), hexc(0x9e9a92), M_CONCRETE, hexc(0x4a3b2a), M_GRASS);
        addSolid(px - 1.2f, px + 1.2f, -16.5f, -15.f, PL + 2.0f, PL + 2.55f, 0, 0, SK_PLANTER);
        addRail({V3(px - 1.2f, PL + 2.55f, -16.48f), V3(px + 1.2f, PL + 2.55f, -16.48f)}, RK_LEDGE, "PLANTER");
        addTree(W, px, -15.75f, PL + 2.55f, R);
    }
    // ===== 3-UP / 3-DOWN bank plaza
    {
        float top = PL + 0.9f;
        slopedBlock(W, 26, 36, -48, -34, PL - 0.01f, top, 0, 0, granite, M_GRANITE, conc, M_CONCRETE);
        addSolid(26, 36, -48, -34, PL, top, 0, 0, SK_GENERIC);
        for (int k = 1; k <= 2; k++) {
            W.aabb2(V3(23.f + k, PL - 0.01f, -48), V3(24.f + k, PL + 0.3f * k, -41), conc, M_CONCRETE, conc, M_CONCRETE);
            W.aabb2(V3(37.f - k + 1, PL - 0.01f, -48), V3(38.f - k + 1, PL + 0.3f * (3 - k), -41), conc, M_CONCRETE, conc, M_CONCRETE);
        }
        addSolid(23, 26, -48, -41, PL, PL, 0.3f, 0, SK_STAIRS);
        addSolid(36, 39, -48, -41, PL, top, -0.3f, 0, SK_STAIRS);
        slopedBlock(W, 20, 26, -41, -34, PL - 0.01f, PL, 0.15f, 0, granite, M_GRANITE, conc, M_CONCRETE);
        addSolid(20, 26, -41, -34, PL, PL, 0.15f, 0, SK_BANK);
        slopedBlock(W, 36, 42, -41, -34, PL - 0.01f, top, -0.15f, 0, granite, M_GRANITE, conc, M_CONCRETE);
        addSolid(36, 42, -41, -34, PL, top, -0.15f, 0, SK_BANK);
        W.aabb2(V3(27.5f, top - 0.01f, -47.6f), V3(34.5f, top + 0.4f, -47.0f), granite, M_GRANITE, hexc(0xa9a8a3), M_GRANITE);
        addSolid(27.5f, 34.5f, -47.6f, -47.0f, top, top + 0.4f, 0, 0, SK_LEDGE);
        addRail({V3(27.5f, top + 0.4f, -47.05f), V3(34.5f, top + 0.4f, -47.05f)}, RK_LEDGE, "TOP LEDGE");
        addRail({V3(27.5f, top + 0.4f, -47.55f), V3(34.5f, top + 0.4f, -47.55f)}, RK_LEDGE, "TOP LEDGE");
        addRail({V3(26, top, -34.05f), V3(36, top, -34.05f)}, RK_LEDGE, "BANK EDGE");
    }
    // ===== sunken fountain pit
    {
        float fl = PL - PIT_D;
        groundQuad(W, PIT_X0, PIT_Z0 + 3, PIT_X1, PIT_Z1 - 3, fl, conc, M_CONCRETE);
        W.quad(V3(PIT_X0, PL, PIT_Z0), V3(PIT_X0, fl, PIT_Z0 + 3), V3(PIT_X1, fl, PIT_Z0 + 3), V3(PIT_X1, PL, PIT_Z0), conc, M_CONCRETE);
        W.quad(V3(PIT_X0, fl, PIT_Z1 - 3), V3(PIT_X0, PL, PIT_Z1), V3(PIT_X1, PL, PIT_Z1), V3(PIT_X1, fl, PIT_Z1 - 3), conc, M_CONCRETE);
        for (float x : {PIT_X0, PIT_X1}) {
            W.quad(V3(x, PL, PIT_Z0), V3(x, PL, PIT_Z0 + 3), V3(x, fl, PIT_Z0 + 3), V3(x, PL, PIT_Z0), granite, M_GRANITE);
            W.quad(V3(x, PL, PIT_Z0 + 3), V3(x, PL, PIT_Z1 - 3), V3(x, fl, PIT_Z1 - 3), V3(x, fl, PIT_Z0 + 3), granite, M_GRANITE);
            W.quad(V3(x, PL, PIT_Z1 - 3), V3(x, PL, PIT_Z1), V3(x, PL, PIT_Z1), V3(x, fl, PIT_Z1 - 3), granite, M_GRANITE);
            W.aabb(V3(x - 0.15f, PL - 0.05f, PIT_Z0), V3(x + 0.15f, PL + 0.02f, PIT_Z1), hexc(0xa8a7a2), M_GRANITE);
            addRail({V3(x, PL + 0.02f, PIT_Z0 + 0.2f), V3(x, PL + 0.02f, PIT_Z1 - 0.2f)}, RK_LEDGE, "FOUNTAIN LEDGE");
        }
        V3 fc(9, fl, -22);
        W.cyl(m4trans(fc), 1.6f, 1.6f, 0.55f, 24, granite, M_GRANITE);
        W.cyl(m4trans(fc + V3(0, 0.44f, 0)), 1.42f, 1.42f, 0.02f, 24, hexc(0x2b6f7a), M_POOL);
        W.cyl(m4trans(fc), 0.32f, 0.22f, 1.35f, 12, granite, M_GRANITE);
        W.cyl(m4trans(fc + V3(0, 1.3f, 0)), 0.2f, 0.95f, 0.35f, 16, granite, M_GRANITE);
        W.cyl(m4trans(fc + V3(0, 1.6f, 0)), 0.8f, 0.8f, 0.02f, 16, hexc(0x2b6f7a), M_POOL);
        W.cyl(m4trans(fc + V3(0, 1.6f, 0)), 0.1f, 0.08f, 0.5f, 8, granite, M_GRANITE);
        addSolid(7.4f, 10.6f, -23.6f, -20.4f, fl, fl + 0.55f, 0, 0, SK_PLANTER);
    }
    // ===== quarter pipes
    addQP(51.0f, -34.f, 0, 18.f, 3.2f, PL);
    addQP(-56.0f, -60.f, 1, 14.f, 3.0f, PL);
    for (auto& q : g_qps) buildQPMesh(W, q);
    // ===== plaza ledges / curbs
    auto ledge = [&](float x0, float x1, float z0, float z1, float h, const char* name, V4 body, float mb, V4 cap) {
        W.aabb2(V3(x0, PL - 0.01f, z0), V3(x1, PL + h - 0.06f, z1), body, mb, body, mb);
        W.aabb(V3(x0 - 0.03f, PL + h - 0.06f, z0 - 0.03f), V3(x1 + 0.03f, PL + h, z1 + 0.03f), cap, M_GRANITE);
        addSolid(x0, x1, z0, z1, PL, PL + h, 0, 0, SK_LEDGE);
        if (x1 - x0 > z1 - z0) { addRail({V3(x0, PL + h, z0 + 0.04f), V3(x1, PL + h, z0 + 0.04f)}, RK_LEDGE, name); addRail({V3(x0, PL + h, z1 - 0.04f), V3(x1, PL + h, z1 - 0.04f)}, RK_LEDGE, name); }
        else { addRail({V3(x0 + 0.04f, PL + h, z0), V3(x0 + 0.04f, PL + h, z1)}, RK_LEDGE, name); addRail({V3(x1 - 0.04f, PL + h, z0), V3(x1 - 0.04f, PL + h, z1)}, RK_LEDGE, name); }
    };
    ledge(-22, -6, -5, -4.4f, 0.5f, "HUB LEDGE", brickWall, M_BRICK, hexc(0xa9a8a3));
    ledge(-24, -8, -38.6f, -38.f, 0.55f, "HUB LEDGE", brickWall, M_BRICK, hexc(0xa9a8a3));
    ledge(16, 30, -8.6f, -8.f, 0.45f, "GRANITE LEDGE", granite, M_GRANITE, hexc(0xb3b2ad));
    ledge(-48, -20, -51.3f, -50.7f, 0.45f, "EMBARCADERO LEDGE", granite, M_GRANITE, hexc(0xb3b2ad));
    ledge(-8, 22, -51.3f, -50.7f, 0.45f, "EMBARCADERO LEDGE", granite, M_GRANITE, hexc(0xb3b2ad));
    {
        W.aabb(V3(-14, PL - 0.01f, -46.f), V3(-2, PL + 0.28f, -45.4f), hexc(0xc8322b), M_PLAIN);
        W.aabb(V3(-14, PL + 0.26f, -46.02f), V3(-2, PL + 0.3f, -45.92f), steel, M_METAL);
        W.aabb(V3(-14, PL + 0.26f, -45.48f), V3(-2, PL + 0.3f, -45.38f), steel, M_METAL);
        addSolid(-14, -2, -46, -45.4f, PL, PL + 0.3f, 0, 0, SK_LEDGE);
        addRail({V3(-14, PL + 0.3f, -45.96f), V3(-2, PL + 0.3f, -45.96f)}, RK_CURB, "RED CURB");
        addRail({V3(-14, PL + 0.3f, -45.44f), V3(-2, PL + 0.3f, -45.44f)}, RK_CURB, "RED CURB");
    }
    // ===== promenade benches
    for (float bx : {-40.f, -25.f, -10.f, 5.f, 20.f, 35.f}) {
        float y = PL + 0.46f;
        for (int s = 0; s < 3; s++) W.aabb(V3(bx - 1.5f, y - 0.07f, -60.3f + s * 0.2f + 0.01f), V3(bx + 1.5f, y, -60.3f + (s + 1) * 0.2f - 0.01f), hexc(0x9b6b43), M_WOOD);
        for (float lx : {bx - 1.2f, bx + 1.2f}) W.aabb(V3(lx - 0.06f, PL, -60.25f), V3(lx + 0.06f, y - 0.07f, -59.75f), hexc(0x30343a), M_METAL);
        addSolid(bx - 1.5f, bx + 1.5f, -60.3f, -59.7f, PL, y, 0, 0, SK_BENCH);
        addRail({V3(bx - 1.5f, y, -59.72f), V3(bx + 1.5f, y, -59.72f)}, RK_BENCH, "BENCH");
        addRail({V3(bx - 1.5f, y, -60.28f), V3(bx + 1.5f, y, -60.28f)}, RK_BENCH, "BENCH");
    }
    // ===== bayside rail
    {
        float y = PL + 1.0f;
        W.limb(V3(-96, y, -71.6f), V3(96, y, -71.6f), 0.05f, 0.05f, hexc(0x5d6b73), M_METAL, 8);
        W.limb(V3(-96, PL + 0.5f, -71.6f), V3(96, PL + 0.5f, -71.6f), 0.025f, 0.025f, hexc(0x5d6b73), M_METAL, 6);
        for (float x = -96; x <= 96; x += 2.5f) W.limb(V3(x, PL, -71.6f), V3(x, y, -71.6f), 0.035f, 0.035f, hexc(0x5d6b73), M_METAL, 6);
        addSolid(-200, 200, -71.75f, -71.45f, PL, y, 0, 0, SK_RAILWALL, true);
        addRail({V3(-96, y, -71.6f), V3(96, y, -71.6f)}, RK_BAYRAIL, "BAYSIDE RAIL");
    }
    // ===== palms, trees, lamps
    for (float px : {-50.f, -35.f, -20.f, 20.f, 35.f, 50.f}) addPalm(W, px, 3.f, PL, R);
    for (float px : {-44.f, 44.f, 60.f, -30.f}) addPalm(W, px, -55.f, PL, R);
    for (float x = -56; x <= 64; x += 14) addLamp(W, x, -69.6f, PL, true);
    for (float x : {-27.f, -12.f, 12.f, 27.f, 42.f, -42.f}) addLamp(W, x, 6.2f, PL, true);
    for (auto& b : blocks) for (int s = -1; s <= 1; s += 2) for (float z = b[0] + 4; z < b[1] - 2; z += 22) {
        addLamp(W, s * 9.9f, z, hillH(z) + PL, false);
        float tz = z + 11; if (tz < b[1] - 3) addTree(W, s * 9.6f, tz, hillH(tz) + PL, R);
    }
    for (float x : {-80.f, -64.f, 64.f, 80.f}) addLamp(W, x, 25.6f, PL, false);
    // ===== hydrants, puddles, manholes/grates, signs
    addHydrant(W, 8.6f, 60, hillH(60) + PL); addHydrant(W, -8.6f, 128, hillH(128) + PL); addHydrant(W, 8.6f, 205, hillH(205) + PL);
    addHydrant(W, -20, 25.4f, PL); addHydrant(W, 24, 25.4f, PL); addHydrant(W, -45, 5.6f, PL); addHydrant(W, 46, 5.6f, PL);
    addPuddle(W, -4.6f, 70, 1.2f); addPuddle(W, 4.4f, 150, 1.1f); addPuddle(W, -8, -12, 1.6f); addPuddle(W, 26, -4, 1.3f);
    addPuddle(W, -36, -63, 1.5f); addPuddle(W, 14, -61, 1.0f); addPuddle(W, 2.5f, 19.5f, 1.4f); addPuddle(W, -60, 12, 1.2f);
    addManhole(W, -2.4f, 118, true); addManhole(W, 2.6f, 62, true); addManhole(W, -30, 12.2f, true); addManhole(W, 2.4f, 210, true);
    addManhole(W, 30, 19.5f, false); addManhole(W, -2.5f, 160, false);
    addGrate(W, 40, -10, true); addGrate(W, -20, -21, true); addGrate(W, -15, 26, false);
    addStreetSign(W, -9.4f, 26.2f, PL, 0, 1); addStreetSign(W, 9.4f, 87.f, hillH(87) + PL, 2, 1); addStreetSign(W, -9.4f, 169.f, hillH(169) + PL, 3, 1);
    // ===== parked cars on the hill (SF curb parking)
    {
        Rng C(4242u);
        for (auto& b : blocks) for (int s = -1; s <= 1; s += 2) for (float z = b[0] + 4; z < b[1] - 4; z += 6.4f) {
            if (!C.chance(0.62f)) continue;
            bool skip = false;
            for (auto& h : g_hydrantPos) if (std::fabs(h.z - z) < 4 && h.x * s > 0) skip = true;
            for (auto& p : g_puddles) if (std::fabs(p.c.z - z) < 4 && p.c.x * s > 0 && std::fabs(p.c.x) > 3.8f) skip = true;
            if (skip) continue;
            float dz = (s > 0) ? -1.f : 1.f, sl = hillS(z);
            V3 X = norm(V3(0, sl * dz, dz)), Z = norm(cross(X, V3(0, 1, 0))), Y = cross(Z, X);
            V3 o(s * 5.9f, hillH(z), z);
            Mesh car; uint32_t cols[] = {0xc0392b, 0x2c3e50, 0xecf0f1, 0x7f8c8d, 0x16a085, 0xf39c12, 0x8e44ad, 0x34495e, 0xd35400, 0x1abc9c};
            buildCarMesh(car, hexc(cols[C.i(10)]), C.chance(0.4f) ? 1 : 0);
            W.append(car, m4basis(X, Y, Z, o));
            addSolid(o.x - 0.95f, o.x + 0.95f, z - 2.3f, z + 2.3f, o.y - 0.2f, hillH(z - 2.3f) + 1.42f, 0, sl, SK_CAR);
        }
    }
    // ===== waterfront commercial row (facing the plaza)
    {
        Rng B(99u);
        for (int s = -1; s <= 1; s += 2) {
            float x = 11.f; int idx = 0;
            while (x < 95.f) {
                float w = B.r(9.f, 15.f); if (x + w > 96.f) w = 96.f - x;
                float xa = (s < 0) ? -(x + w) : x, xb = (s < 0) ? -x : x + w;
                Frame F(V3(xb, PL, 27.f), V3(0, 0, -1));
                int floors = (std::fabs(xa + xb) * 0.5f > 38 && std::fabs(xa + xb) * 0.5f < 54) ? 3 : 2 + B.i(3);
                int sign = (idx == 0) ? (s < 0 ? 0 : 1) : (B.chance(0.35f) ? 2 + B.i(4) : -1);
                int aw = (idx == 0 || B.chance(0.5f)) ? B.i(4) : -1;
                buildShop(W, F, w, 14.f, floors, 0.f, sign, aw, B, B.chance(0.4f));
                addSolid(xa, xb, 27.f, 41.f, PL - 1.f, PL + 4.2f + (floors - 1) * 3.4f + 1.f, 0, 0, SK_BUILDING);
                if (idx == 0) { // cafe tables
                    for (int t = 0; t < 2; t++) {
                        float tx = (s < 0 ? -1.f : 1.f) * (x + 2.5f + t * 3.2f), tz = 25.6f;
                        W.cyl(m4trans(V3(tx, PL, tz)), 0.05f, 0.05f, 0.72f, 6, hexc(0x333333), M_METAL);
                        W.cyl(m4trans(V3(tx, PL + 0.72f, tz)), 0.42f, 0.42f, 0.04f, 12, hexc(0xf4f1ea), M_PLAIN);
                        W.cyl(m4trans(V3(tx, PL + 0.72f, tz)), 0.03f, 0.03f, 1.4f, 6, hexc(0x777777), M_METAL);
                        W.cyl(m4trans(V3(tx, PL + 2.0f, tz)), 1.1f, 0.05f, 0.35f, 12, s < 0 ? hexc(0x2f5d34) : hexc(0xb22234), M_PLAIN);
                        for (int c = -1; c <= 1; c += 2) W.aabb(V3(tx + c * 0.6f - 0.2f, PL, tz - 0.2f), V3(tx + c * 0.6f + 0.2f, PL + 0.45f, tz + 0.2f), hexc(0x3a3f44), M_METAL);
                        addSolid(tx - 0.42f, tx + 0.42f, tz - 0.42f, tz + 0.42f, PL, PL + 0.76f, 0, 0, SK_GENERIC);
                    }
                    Frame MB(V3((s < 0 ? -1.f : 1.f) * (x + 9.f), PL, 25.0f), V3(0, 0, -1));
                    fquadUV(W, MB, -0.3f, 0.1f, 0.3f, 0.9f, 0.0f, rgb(1, 1, 1), g_uv.menuBoard);
                }
                x += w; idx++;
            }
        }
    }
    // ===== hill rowhouses (with corner cafes)
    auto rowAlongZ = [&](float xFace, int side, float za, float zb, int cafeStart, int cafeEnd) {
        float z = za; bool first = true;
        while (z < zb - 4.5f) {
            float w = R.r(6.0f, 7.6f); if (z + w > zb - 4.5f) w = zb - z;
            bool last = (z + w >= zb - 0.01f);
            V3 outward(side < 0 ? 1.f : -1.f, 0, 0);
            float zo = side < 0 ? z + w : z;
            float hmax = std::max(hillH(z), hillH(z + w)) + PL, hmin = std::min(hillH(z), hillH(z + w)) + PL;
            Frame F(V3(xFace, hmax, zo), outward);
            int floors = 3 + (R.chance(0.2f) ? 1 : 0) - (R.chance(0.15f) ? 1 : 0);
            int cafe = (first && cafeStart >= 0) ? cafeStart : ((last && cafeEnd >= 0) ? cafeEnd : -1);
            float topY;
            if (cafe >= 0) { buildShop(W, F, w, 12.f, 3, hmax - hmin, cafe, cafe % 4, R, false); topY = hmax + 4.2f + 2 * 3.4f + 1; }
            else { buildRowhouse(W, F, w, 12.f, floors, R.i(3), hmax - hmin, R, true); topY = hmax + 3.0f + (floors - 1) * 3.1f + 1; }
            float x0 = side < 0 ? xFace - 12 : xFace, x1 = side < 0 ? xFace : xFace + 12;
            addSolid(x0, x1, z, z + w, hmin - 1.f, topY, 0, 0, SK_BUILDING);
            z += w; first = false;
        }
    };
    rowAlongZ(-10.5f, -1, 44.f, 86.5f, -1, 2); rowAlongZ(10.5f, 1, 44.f, 86.5f, -1, -1);
    rowAlongZ(-10.5f, -1, 107.5f, 168.5f, -1, 3); rowAlongZ(10.5f, 1, 107.5f, 168.5f, 5, -1);
    rowAlongZ(-10.5f, -1, 189.5f, 241.5f, -1, -1); rowAlongZ(10.5f, 1, 189.5f, 241.5f, 4, -1);
    // cross-street rows
    auto rowAlongX = [&](float zFace, int side, float xa, float xb, bool detail) {
        float x = xa;
        while (x < xb - 4) {
            float w = R.r(6.5f, 8.5f); if (x + w > xb) w = xb - x;
            V3 outward(0, 0, side < 0 ? 1.f : -1.f);
            float xo = side < 0 ? x : x + w;
            float zBack = side < 0 ? zFace - 12 : zFace + 12;
            float hmax = hillH(zFace) + PL, hmin = std::min(hillH(zFace), hillH(zBack)) + PL;
            Frame F(V3(xo, hmax, zFace), outward);
            int floors = 3 + (R.chance(0.25f) ? 1 : 0);
            buildRowhouse(W, F, w, 12.f, floors, R.i(3), hmax - hmin, R, detail);
            addSolid(x, x + w, std::min(zFace, zBack), std::max(zFace, zBack), hmin - 1.f, hmax + 3.f + (floors - 1) * 3.1f + 1.f, 0, 0, SK_BUILDING);
            x += w;
        }
    };
    for (float c : {97.f, 179.f}) for (int sx = -1; sx <= 1; sx += 2) {
        float xa = sx < 0 ? -100.f : 22.5f, xb = sx < 0 ? -22.5f : 100.f;
        rowAlongX(c - 10.5f, -1, xa, xb, false); rowAlongX(c + 10.5f, 1, xa, xb, false);
    }
    rowAlongX(262.5f, 1, -100, 100, false);
    for (int sx = -1; sx <= 1; sx += 2) rowAlongX(241.5f, -1, sx < 0 ? -100.f : 22.5f, sx < 0 ? -22.5f : 100.f, false);
    // background block masses
    {
        Rng B(31337u);
        float zr[3][2] = {{43, 74}, {121, 156}, {203, 229}};
        for (auto& r : zr) for (int s = -1; s <= 1; s += 2) for (float x = 24; x < 110; x += 13) for (float z = r[0]; z < r[1]; z += 13) {
            float xa = s * x, xb = s * (x + 12); if (xa > xb) std::swap(xa, xb);
            float h = B.r(7, 15), by = hillH(z) - 1.f;
            V4 c = mixc(hexc(HOUSE_COLS[B.i(NCOL(HOUSE_COLS))]), hexc(0xb0aaa0), 0.4f);
            W.aabb2(V3(xa, by, z), V3(xb, by + h, z + 12), c, M_SIDING, hexc(0x5a5a60), M_PLAIN);
            for (float fy = by + 3.5f; fy < by + h - 1.5f; fy += 3.2f) {
                W.quad(V3(xa + 0.6f, fy, z - 0.02f), V3(xb - 0.6f, fy, z - 0.02f), V3(xb - 0.6f, fy + 1.5f, z - 0.02f), V3(xa + 0.6f, fy + 1.5f, z - 0.02f), rgb(0.6f, 0.7f, 0.8f), M_GLASS);
                W.quad(V3(xa + 0.6f, fy, z + 12.02f), V3(xb - 0.6f, fy, z + 12.02f), V3(xb - 0.6f, fy + 1.5f, z + 12.02f), V3(xa + 0.6f, fy + 1.5f, z + 12.02f), rgb(0.6f, 0.7f, 0.8f), M_GLASS);
            }
            if (B.chance(0.25f)) W.cyl(m4trans(V3((xa + xb) / 2, by + h, z + 6)), 1.2f, 1.2f, 2.2f, 10, hexc(0x7a5a3a), M_WOOD);
        }
    }
    // ===== waterfront landmarks: ferry-style clock tower building (east), pier shed (west)
    {
        V4 stone = hexc(0xe3dccb);
        W.aabb2(V3(70, PL - 0.5f, -70), V3(150, PL + 12, -44), stone, M_PLAIN, hexc(0x8f8a80), M_PLAIN);
        for (float z = -68; z < -46; z += 3.0f) {
            W.quad(V3(69.98f, PL + 1.0f, z), V3(69.98f, PL + 1.0f, z + 2.0f), V3(69.98f, PL + 4.5f, z + 2.0f), V3(69.98f, PL + 4.5f, z), rgb(0.6f, 0.7f, 0.8f), M_GLASS);
            W.quad(V3(69.98f, PL + 6.5f, z), V3(69.98f, PL + 6.5f, z + 2.0f), V3(69.98f, PL + 9.5f, z + 2.0f), V3(69.98f, PL + 9.5f, z), rgb(0.6f, 0.7f, 0.8f), M_GLASS);
        }
        for (float x = 72; x < 148; x += 3.0f) W.quad(V3(x, PL + 1.0f, -44.0f + 0.02f), V3(x + 2.0f, PL + 1.0f, -44.0f + 0.02f), V3(x + 2.0f, PL + 4.5f, -44.0f + 0.02f), V3(x, PL + 4.5f, -44.0f + 0.02f), rgb(0.6f, 0.7f, 0.8f), M_GLASS);
        addSolid(70, 150, -72, -44, PL - 1, PL + 13, 0, 0, SK_BUILDING);
        V3 tc(78, PL + 12, -57);
        W.aabb(tc + V3(-4.5f, 0, -4.5f), tc + V3(4.5f, 34, 4.5f), stone, M_PLAIN);
        for (int k = 0; k < 6; k++) W.aabb(tc + V3(-4.6f, 4 + k * 5.f, -1.2f), tc + V3(4.6f, 6.5f + k * 5.f, 1.2f), rgb(0.6f, 0.7f, 0.8f), M_GLASS);
        W.aabb(tc + V3(-5.2f, 34, -5.2f), tc + V3(5.2f, 44, 5.2f), stone, M_PLAIN);
        Frame cf[4] = {Frame(tc + V3(-5.21f, 39, 0), V3(-1, 0, 0)), Frame(tc + V3(5.21f, 39, 0), V3(1, 0, 0)), Frame(tc + V3(0, 39, 5.21f), V3(0, 0, 1)), Frame(tc + V3(0, 39, -5.21f), V3(0, 0, -1))};
        for (auto& f : cf) fquadUV(W, f, -3.5f, -3.5f, 3.5f, 3.5f, 0.0f, rgb(1, 1, 1), g_uv.clock);
        W.aabb(tc + V3(-4.0f, 44, -4.0f), tc + V3(4.0f, 52, 4.0f), stone, M_PLAIN);
        W.cyl(m4trans(tc + V3(0, 52, 0)), 3.6f, 0.4f, 12, 8, hexc(0x8a9a8c), M_METAL);
        W.limb(tc + V3(0, 63, 0), tc + V3(0, 70, 0), 0.25f, 0.05f, hexc(0x8a9a8c), M_METAL, 6);
        // pier shed
        V4 shed = hexc(0xd9d3c3);
        W.aabb2(V3(-160, -2, -100), V3(-75, PL + 11, -44), shed, M_PLAIN, hexc(0x6f7c74), M_PLAIN);
        Frame pf(V3(-74.98f, PL, -72), V3(1, 0, 0));
        fquad(W, pf, -10, 0.2f, 10, 7.5f, 0.01f, hexc(0x46524a), M_PLAIN);
        for (int i = 0; i < 6; i++) fquad(W, pf, -9.2f + i * 3.1f, 0.6f, -7.4f + i * 3.1f, 6.8f, 0.03f, rgb(0.6f, 0.7f, 0.8f), M_GLASS);
        fquadUV(W, pf, -6, 8.2f, 6, 10.6f, 0.03f, rgb(1, 1, 1), g_uv.pierSign);
        addSolid(-160, -75, -100, -44, -2, PL + 12, 0, 0, SK_BUILDING);
        // pilings
        for (float x = -150; x < -76; x += 6) for (float z = -98; z < -73; z += 6) W.cyl(m4trans(V3(x, -6, z)), 0.35f, 0.35f, 4.5f, 6, hexc(0x4a3b2e), M_WOOD);
    }
    // ===== billboards (cheeky 2026 startup ads)
    addBillboard(W, V3(-45, PL, 34), V3(0, 0, -1), 12, 6, 13.0f, g_uv.billboard[0]);
    addBillboard(W, V3(48, PL, 34), V3(0, 0, -1), 12, 6, 13.0f, g_uv.billboard[1]);
    addBillboard(W, V3(-18, hillH(38) + PL, 38), V3(0, 0, 1), 11, 5.5f, 12.0f, g_uv.billboard[2]);
    addBillboard(W, V3(18, hillH(38) + PL, 38), V3(0, 0, 1), 11, 5.5f, 12.0f, g_uv.billboard[3]);
    addBillboard(W, V3(-16.5f, hillH(84) + PL, 82.f), V3(0, 0, 1), 10, 5, 11.5f, g_uv.billboard[4]);
    addBillboard(W, V3(16.5f, hillH(166) + PL, 164.f), V3(0, 0, 1), 10, 5, 11.5f, g_uv.billboard[5]);
    addBillboard(W, V3(0, hillH(262) + PL, 266.f), V3(0, 0, -1), 13, 6.5f, 12.5f, g_uv.billboard[6]);
    addBillboard(W, V3(74, PL + 12, -50.f), V3(-1, 0, 0), 10, 5, 2.0f, g_uv.billboard[7]);
    addBillboard(W, V3(-78, PL + 11, -54.f), V3(1, 0, 0), 10, 5, 2.0f, g_uv.billboard[8]);
    addBillboard(W, V3(-61.5f, PL + 2.0f, -24.f), V3(1, 0, 0), 9, 4.5f, 3.2f, g_uv.billboard[9]);
    // posters on lamp posts along the hill
    {
        Rng P(555u); int k = 0;
        for (auto& lh : g_lampHeads) {
            if (lh.z < 30 || P.chance(0.5f)) continue;
            Frame f(V3(lh.x, lh.y - 3.0f, lh.z), V3(lh.x > 0 ? -1.f : 1.f, 0, 0));
            fquadUV(W, f, -0.25f, 0, 0.25f, 0.75f, 0.1f, rgb(1, 1, 1), g_uv.poster[(k++) % g_uv.nPosters]);
        }
    }
    buildSkyline(W);

    // ===== named gaps
    g_gaps.push_back({"8 STAIR GAP", -62, -37.6f, -30, -18, PL + 1.8f, -30.6f, 6, -34, -14, 750, false});
    g_gaps.push_back({"FOUNTAIN GAP", -6, 6.2f, -30, -14, PL - 0.1f, 11.8f, 24, -30, -14, 600, true});
    g_gaps.push_back({"3-UP 3-DOWN", 14, 26.5f, -48, -34, PL - 0.1f, 35.5f, 48, -48, -34, 500, true});
    g_gaps.push_back({"TERRACE DROP", -62, -38, -34, -14, PL + 1.8f, -62, -38, -13.8f, 2, 300, false});
    g_gaps.push_back({"TERRACE DROP", -62, -38.5f, -34, -14, PL + 1.8f, -37.5f, -20, -34, -30.9f, 300, false});
    g_gaps.push_back({"CURB HOP", -60, 60, 9.5f, 23.5f, -0.2f, -60, 60, -14, 5.5f, 150, false});
    g_gaps.push_back({"CREST AIR", -7, 7, 84, 93, -1, -7, 7, 30, 83, 400, false});
    g_gaps.push_back({"CREST AIR", -7, 7, 166, 175, -1, -7, 7, 108, 165, 400, false});
    g_gaps.push_back({"TOP CREST AIR", -7, 7, 238, 248, -1, -7, 7, 190, 237, 400, false});
    g_gaps.push_back({"BANK TO BANK", 19, 26.2f, -41, -34, PL - 0.1f, 36, 43, -41, -34, 450, true});

    // ===== spots
    g_spots.push_back({"HILL TOP", V3(0, 0, 249), -PI / 2});
    g_spots.push_back({"PLAZA", V3(-2, 0, -2), -PI / 2});
    g_spots.push_back({"STAIR TERRACE", V3(-56, 0, -24), 0});
    g_spots.push_back({"PROMENADE", V3(-30, 0, -65), 0});
    g_spots.push_back({"BANK PLAZA", V3(8, 0, -38), 0});
    for (auto& s : g_spots) s.p.y = groundAt(s.p.x, s.p.z, 100.f).h;
}

// ---------------------------------------------------------------------------
//  Sound effect IDs (implemented in the audio section) + forward decls
// ---------------------------------------------------------------------------
enum Sfx { SFX_POP = 0, SFX_LAND, SFX_BELL, SFX_CHIME, SFX_CAUTION, SFX_BOTBEEP, SFX_BOTSAD, SFX_PIGEON, SFX_GULL, SFX_SPLASH,
           SFX_GEYSER, SFX_DING, SFX_LETTER, SFX_BAIL, SFX_CHEER, SFX_YELL, SFX_GONG, SFX_FLIP, SFX_GRINDSTART, SFX_COMBO, SFX_CLICK, SFX_SHUTTER, SFX_COUNT };
static void sfx(int id, float vol = 1.f, float pitch = 1.f, const V3* pos = nullptr);

static V3 g_camPos, g_camFwd(0, 0, -1), g_camRight(1, 0, 0), g_camUp(0, 1, 0);
static float g_time = 0;        // world clock (keeps running during replay)

// ---------------------------------------------------------------------------
//  Particles
// ---------------------------------------------------------------------------
enum { PM_SOFT = 0, PM_FOG = 1, PM_ADD = 2 };
struct Particle { V3 p, v; float life, maxLife, size, grow, drag, grav; V4 c; int mode; };
static std::vector<Particle> g_parts;
static void emit(const V3& p, const V3& v, float life, float size, V4 c, int mode, float grav = 0, float drag = 0, float grow = 0) {
    if (g_parts.size() > 7000) return;
    g_parts.push_back({p, v, life, life, size, grow, drag, grav, c, mode});
}
static void updateParticles(float dt) {
    for (size_t i = 0; i < g_parts.size();) {
        Particle& q = g_parts[i];
        q.v.y -= q.grav * dt; q.v *= std::max(0.f, 1.f - q.drag * dt); q.p += q.v * dt; q.life -= dt; q.size += q.grow * dt;
        if (q.mode != PM_ADD && q.grav > 0) { float gh = terrainH(q.p.x, q.p.z); if (q.p.y < gh && q.p.z > SEAWALL_Z) { q.p.y = gh; q.v.y *= -0.2f; q.v.x *= 0.5f; q.v.z *= 0.5f; } }
        if (q.life <= 0) { q = g_parts.back(); g_parts.pop_back(); } else i++;
    }
}
static void buildParticleMesh(Mesh& soft, Mesh& add) {
    for (const Particle& q : g_parts) {
        float t = q.life / q.maxLife;
        V4 c = q.c;
        if (q.mode == PM_ADD) {
            V3 tail = q.p - q.v * 0.035f; V3 d = q.p - tail; V3 w = norm(cross(d, g_camFwd)) * q.size;
            if (len2(d) < 1e-6f) w = g_camRight * q.size;
            c.w *= t;
            add.vert(tail - w, V3(), c, V2(-1, 0), 2); add.vert(tail + w, V3(), c, V2(1, 0), 2); add.vert(q.p + w, V3(), c, V2(1, 0), 2);
            add.vert(tail - w, V3(), c, V2(-1, 0), 2); add.vert(q.p + w, V3(), c, V2(1, 0), 2); add.vert(q.p - w, V3(), c, V2(-1, 0), 2);
            continue;
        }
        c.w *= std::min(1.f, t * 2.5f) * std::min(1.f, (1 - t) * 8.f + 0.2f);
        V3 r = g_camRight * q.size, u = g_camUp * q.size;
        soft.vert(q.p - r - u, V3(), c, V2(-1, -1), 0); soft.vert(q.p + r - u, V3(), c, V2(1, -1), 0); soft.vert(q.p + r + u, V3(), c, V2(1, 1), 0);
        soft.vert(q.p - r - u, V3(), c, V2(-1, -1), 0); soft.vert(q.p + r + u, V3(), c, V2(1, 1), 0); soft.vert(q.p - r + u, V3(), c, V2(-1, 1), 0);
    }
}

// Rolling fog banks ("Karl") drifting in off the bay
struct FogSheet { V3 p; float w, h, seed, a, speed; };
static std::vector<FogSheet> g_fog;
static void initFog() {
    Rng R(909u);
    for (int i = 0; i < 26; i++) g_fog.push_back({V3(R.r(-900, 900), R.r(6, 40), R.r(-900, -110)), R.r(220, 420), R.r(35, 70), R.f(), R.r(0.35f, 0.7f), R.r(2.f, 5.f)});
}
static void updateFog(float dt) {
    for (auto& f : g_fog) { f.p.z += f.speed * dt; f.p.x += 1.2f * dt; if (f.p.z > -100) { f.p.z = -950; f.p.x = g_rng.r(-900, 900); } }
}
static void buildFogMesh(Mesh& M, float fogLevel) {
    for (auto& f : g_fog) {
        V3 toCam = flat(g_camPos - f.p); V3 n = norm(toCam); V3 r = cross(V3(0, 1, 0), n);
        float fade = smoothstepf(-950, -800, f.p.z) * (1 - smoothstepf(-180, -100, f.p.z));
        V4 c(f.seed, std::fmod(f.seed * 7.13f, 1.f), 0, f.a * fade * fogLevel);
        V3 R = r * (f.w * 0.5f), U(0, f.h * 0.5f, 0);
        M.vert(f.p - R - U, V3(), c, V2(-1, -1), 1); M.vert(f.p + R - U, V3(), c, V2(1, -1), 1); M.vert(f.p + R + U, V3(), c, V2(1, 1), 1);
        M.vert(f.p - R - U, V3(), c, V2(-1, -1), 1); M.vert(f.p + R + U, V3(), c, V2(1, 1), 1); M.vert(f.p - R + U, V3(), c, V2(-1, 1), 1);
    }
}

// ---------------------------------------------------------------------------
//  Humanoid body drawing (shared by pedestrians and the skater)
// ---------------------------------------------------------------------------
struct Joints { V3 head, neck, chest, pelvis, sh[2], el[2], ha[2], hip[2], kn[2], an[2], toe[2]; V3 fwd, up; };
struct Look { V4 skin, shirt, pants, shoes, hair, hat; int hatType = 0; int acc = 0; bool hoodie = false; bool longHair = false; };

static void drawShoe(Mesh& D, const V3& ankle, const V3& toe, const V3& up, V4 c) {
    V3 X = norm(toe - ankle); V3 Z = norm(cross(X, up)); V3 Y = cross(Z, X);
    V3 ctr = (ankle + toe) * 0.5f - Y * 0.03f;
    D.box(m4basis(X, Y, Z, ctr), V3(len(toe - ankle) * 0.5f + 0.04f, 0.045f, 0.055f), c, M_PLAIN);
    D.box(m4basis(X, Y, Z, ctr - Y * 0.045f), V3(len(toe - ankle) * 0.5f + 0.045f, 0.012f, 0.058f), hexc(0xeeeeee), M_PLAIN);
}
static void drawBody(Mesh& D, const Joints& J, const Look& L) {
    V3 side = norm(cross(J.fwd, J.up));
    D.limb(J.pelvis - J.up * 0.05f, J.chest, 0.14f, 0.17f, L.shirt, M_PLAIN, 10);
    D.limb(J.sh[0], J.sh[1], 0.07f, 0.07f, L.shirt, M_PLAIN, 8);
    D.ball(J.sh[0], 0.075f, L.shirt, M_PLAIN, 8, 5); D.ball(J.sh[1], 0.075f, L.shirt, M_PLAIN, 8, 5);
    D.limb(J.hip[0], J.hip[1], 0.11f, 0.11f, L.pants, M_PLAIN, 8);
    D.ball(J.hip[0], 0.1f, L.pants, M_PLAIN, 8, 5); D.ball(J.hip[1], 0.1f, L.pants, M_PLAIN, 8, 5);
    for (int i = 0; i < 2; i++) {
        D.limb(J.hip[i], J.kn[i], 0.085f, 0.068f, L.pants, M_PLAIN, 8);
        D.ball(J.kn[i], 0.068f, L.pants, M_PLAIN, 8, 4);
        D.limb(J.kn[i], J.an[i], 0.064f, 0.052f, L.pants, M_PLAIN, 8);
        drawShoe(D, J.an[i], J.toe[i], J.up, L.shoes);
        D.limb(J.sh[i], J.el[i], 0.055f, 0.048f, L.shirt, M_PLAIN, 7);
        D.ball(J.el[i], 0.048f, L.hoodie ? L.shirt : L.skin, M_PLAIN, 7, 4);
        D.limb(J.el[i], J.ha[i], 0.045f, 0.038f, L.hoodie ? L.shirt : L.skin, M_PLAIN, 7);
        D.ball(J.ha[i], 0.045f, L.skin, M_PLAIN, 7, 4);
    }
    D.limb(J.chest, J.neck, 0.05f, 0.05f, L.skin, M_PLAIN, 6);
    V3 hu = norm(J.head - J.neck);
    M4 hm = m4basis(J.fwd, hu, side, J.head);
    D.ellipsoid(hm, V3(0.105f, 0.125f, 0.1f), L.skin, M_PLAIN, 10, 7);
    D.ellipsoid(hm * m4trans(V3(-0.02f, 0.035f, 0)), V3(0.108f, 0.11f, 0.105f), L.hair, M_PLAIN, 10, 6);
    if (L.longHair) D.ellipsoid(hm * m4trans(V3(-0.07f, -0.08f, 0)), V3(0.06f, 0.14f, 0.1f), L.hair, M_PLAIN, 8, 5);
    D.ball(m4pt(hm, V3(0.095f, 0.015f, -0.035f)), 0.014f, hexc(0x111111), M_PLAIN, 5, 3);
    D.ball(m4pt(hm, V3(0.095f, 0.015f, 0.035f)), 0.014f, hexc(0x111111), M_PLAIN, 5, 3);
    if (L.hatType == 1) { D.ellipsoid(hm * m4trans(V3(-0.01f, 0.07f, 0)), V3(0.11f, 0.07f, 0.11f), L.hat, M_PLAIN, 10, 5); D.box(hm * m4trans(V3(0.11f, 0.06f, 0)), V3(0.07f, 0.01f, 0.08f), L.hat, M_PLAIN); }
    if (L.hatType == 2) D.ellipsoid(hm * m4trans(V3(-0.01f, 0.08f, 0)), V3(0.115f, 0.09f, 0.112f), L.hat, M_PLAIN, 10, 5);
    if (L.hatType == 3) { D.cyl(hm * m4trans(V3(0, 0.07f, 0)), 0.2f, 0.2f, 0.01f, 12, L.hat, M_PLAIN); D.cyl(hm * m4trans(V3(0, 0.07f, 0)), 0.1f, 0.09f, 0.1f, 10, L.hat, M_PLAIN); }
    if (L.acc == 5) D.box(m4basis(J.fwd, norm(J.chest - J.pelvis), side, (J.chest + J.pelvis) * 0.5f - J.fwd * 0.2f + J.up * 0.05f), V3(0.08f, 0.2f, 0.15f), hexc(0x2d3436), M_PLAIN);
}

// ---------------------------------------------------------------------------
//  Vehicles: robotaxis, cable car, historic streetcar
// ---------------------------------------------------------------------------
enum VehType { VT_ROBOTAXI = 0, VT_CABLECAR, VT_STREETCAR };
struct Vehicle {
    int type = 0; std::vector<V3> path; std::vector<float> cum; float total = 0; bool pingpong = false;
    float u = 0; int dir = 1; float speed = 0, maxSpeed = 9, target = 9;
    V3 pos, vel; float yaw = 0, pitch = 0; float caution = 0, lidar = 0, stopT = 0, bellCool = 0, chimeCool = 0, brake = 0;
    float hl = 2.3f, hw = 0.95f, height = 1.55f; bool cautionChimed = false;
};
static std::vector<Vehicle> g_veh;
struct VehRS { V3 pos; float yaw, pitch, caution, lidar, brake; int type; };
static std::vector<VehRS> g_vehRS;

static std::vector<V3> roundPath(const std::vector<V3>& p, float r) {
    std::vector<V3> o; o.push_back(p[0]);
    for (size_t i = 1; i + 1 < p.size(); i++) {
        V3 a = norm(p[i] - p[i - 1]), b = norm(p[i + 1] - p[i]);
        V3 s = p[i] - a * r, e = p[i] + b * r;
        for (int k = 0; k <= 8; k++) { float t = k / 8.f; V3 q1 = lerp3(s, p[i], t), q2 = lerp3(p[i], e, t); o.push_back(lerp3(q1, q2, t)); }
    }
    o.push_back(p.back());
    return o;
}
static void vehSetPath(Vehicle& v, const std::vector<V3>& p) {
    v.path = p; v.cum.assign(p.size(), 0.f);
    for (size_t i = 1; i < p.size(); i++) v.cum[i] = v.cum[i - 1] + len(flat(p[i] - p[i - 1]));
    v.total = v.cum.back();
}
static V3 vehPathAt(const Vehicle& v, float u, V3* dir) {
    u = clampf(u, 0, v.total);
    size_t i = std::upper_bound(v.cum.begin(), v.cum.end(), u) - v.cum.begin();
    if (i == 0) i = 1;
    if (i >= v.path.size()) i = v.path.size() - 1;
    float L = v.cum[i] - v.cum[i - 1]; float t = L > 1e-4f ? (u - v.cum[i - 1]) / L : 0;
    if (dir) *dir = norm(flat(v.path[i] - v.path[i - 1]));
    return lerp3(v.path[i - 1], v.path[i], t);
}
static Mesh g_meshRobotaxi, g_meshCableCar, g_meshStreetcar, g_meshBot, g_meshFerry, g_meshSail;

static void buildCableCarMesh(Mesh& M) {
    V4 red = hexc(0xa3201c), cream = hexc(0xf1e4c3), wood = hexc(0x7a4b2a), dark = hexc(0x222222), brass = hexc(0xd4a64a), blue = hexc(0x2a4a7a);
    M.box(m4trans(V3(0, 0.6f, 0)), V3(4.2f, 0.18f, 1.25f), dark, M_PLAIN);
    M.box(m4trans(V3(0, 0.85f, 0)), V3(4.3f, 0.08f, 1.3f), wood, M_WOOD);
    M.box(m4trans(V3(0, 1.25f, 0)), V3(2.0f, 0.4f, 1.26f), red, M_PLAIN);
    M.box(m4trans(V3(0, 2.25f, 0)), V3(2.0f, 0.6f, 1.24f), cream, M_PLAIN);
    for (int s = -1; s <= 1; s += 2) for (int i = 0; i < 5; i++) {
        float x = -1.6f + i * 0.8f;
        M.quad(V3(x - 0.3f, 1.75f, s * 1.25f), V3(x + 0.3f, 1.75f, s * 1.25f), V3(x + 0.3f, 2.65f, s * 1.25f), V3(x - 0.3f, 2.65f, s * 1.25f), rgb(0.55f, 0.65f, 0.72f), M_GLASS);
    }
    for (int e = -1; e <= 1; e += 2) {
        float xc = e * 3.15f;
        M.box(m4trans(V3(xc, 1.15f, 0)), V3(1.1f, 0.3f, 1.26f), cream, M_PLAIN);
        M.box(m4trans(V3(xc, 1.15f, 0)), V3(1.12f, 0.06f, 1.27f), red, M_PLAIN);
        M.box(m4trans(V3(xc, 1.5f, 0)), V3(0.9f, 0.05f, 0.4f), wood, M_WOOD);
        for (int s = -1; s <= 1; s += 2) for (int k = 0; k < 3; k++) M.limb(V3(xc - 0.9f + k * 0.9f, 0.9f, s * 1.22f), V3(xc - 0.9f + k * 0.9f, 2.95f, s * 1.22f), 0.03f, 0.03f, brass, M_METAL, 6);
        M.box(m4trans(V3(e * 4.3f, 1.4f, 0)), V3(0.05f, 0.55f, 1.2f), cream, M_PLAIN);
        M.box(m4trans(V3(e * 4.33f, 1.1f, 0)), V3(0.05f, 0.1f, 0.12f), hexc(0xfff5d6), M_EMIT);
        Frame F(V3(e * 4.36f, 2.95f, 0), V3((float)e, 0, 0));
        fquadUV(M, F, -0.8f, 0, 0.8f, 0.3f, 0.0f, rgb(1, 1, 1), g_uv.cableSign);
        fquadUV(M, F, -1.15f, 0, -0.85f, 0.3f, 0.0f, rgb(1, 1, 1), g_uv.number26);
    }
    M.box(m4trans(V3(0, 3.0f, 0)), V3(4.45f, 0.08f, 1.38f), hexc(0x5b2a1f), M_PLAIN);
    M.box(m4trans(V3(0, 3.15f, 0)), V3(2.0f, 0.08f, 0.7f), hexc(0x5b2a1f), M_PLAIN);
    M.box(m4trans(V3(0, 2.92f, 0)), V3(4.4f, 0.05f, 1.32f), blue, M_PLAIN);
    M.cyl(m4trans(V3(0, 3.23f, 0)), 0.1f, 0.12f, 0.15f, 10, brass, M_METAL);
    for (int e = -1; e <= 1; e += 2) for (int s = -1; s <= 1; s += 2) M.limb(V3(e * 2.8f, 0.32f, s * 0.75f - 0.08f), V3(e * 2.8f, 0.32f, s * 0.75f + 0.08f), 0.3f, 0.3f, dark, M_METAL, 10);
}
static void buildStreetcarMesh(Mesh& M) {
    V4 lower = hexc(0xe0712b), upper = hexc(0xf6e7c8), dark = hexc(0x222222), roof = hexc(0x9aa0a6);
    M.box(m4trans(V3(0, 0.6f, 0)), V3(6.6f, 0.2f, 1.25f), dark, M_PLAIN);
    M.box(m4trans(V3(0, 1.3f, 0)), V3(6.5f, 0.5f, 1.3f), lower, M_METAL);
    M.box(m4trans(V3(0, 2.35f, 0)), V3(6.5f, 0.55f, 1.28f), upper, M_PLAIN);
    for (int e = -1; e <= 1; e += 2) {
        M.cyl(m4basis(V3(0, 0, 1), V3(1, 0, 0) * (float)e, V3(0, 1, 0) * (float)-e, V3(e * 6.5f, 0.8f, 0)) * m4id(), 1.28f, 1.28f, 0.01f, 12, lower, M_METAL, false);
        M.box(m4trans(V3(e * 6.75f, 1.8f, 0)), V3(0.25f, 1.0f, 1.0f), lower, M_METAL);
        M.quad(V3(e * 7.01f, 2.0f, -0.8f), V3(e * 7.01f, 2.0f, 0.8f), V3(e * 7.01f, 2.75f, 0.8f), V3(e * 7.01f, 2.75f, -0.8f), rgb(0.5f, 0.6f, 0.7f), M_GLASS);
        Frame F(V3(e * 7.02f, 2.85f, 0), V3((float)e, 0, 0));
        fquadUV(M, F, -0.8f, 0, 0.8f, 0.25f, 0.0f, rgb(1, 1, 1), g_uv.streetcarSign);
        M.box(m4trans(V3(e * 7.02f, 1.2f, 0)), V3(0.03f, 0.1f, 0.15f), hexc(0xfff5d6), M_EMIT);
    }
    for (int s = -1; s <= 1; s += 2) for (int i = 0; i < 9; i++) {
        float x = -5.6f + i * 1.4f;
        M.quad(V3(x - 0.55f, 2.0f, s * 1.29f), V3(x + 0.55f, 2.0f, s * 1.29f), V3(x + 0.55f, 2.75f, s * 1.29f), V3(x - 0.55f, 2.75f, s * 1.29f), rgb(0.55f, 0.65f, 0.72f), M_GLASS);
    }
    M.box(m4trans(V3(0, 2.98f, 0)), V3(6.6f, 0.1f, 1.2f), roof, M_METAL);
    M.limb(V3(-3.0f, 3.05f, 0), V3(1.5f, 5.4f, 0), 0.03f, 0.03f, dark, M_METAL, 6);
    for (int e = -1; e <= 1; e += 2) for (int s = -1; s <= 1; s += 2) M.limb(V3(e * 4.5f, 0.35f, s * 0.72f - 0.08f), V3(e * 4.5f, 0.35f, s * 0.72f + 0.08f), 0.32f, 0.32f, dark, M_METAL, 10);
}
static void buildBotMesh(Mesh& M) {
    V4 white = hexc(0xf4f4f0), gray = hexc(0x3a3d42), dark = hexc(0x1a1a1a), orange = hexc(0xff7a1a);
    M.box(m4trans(V3(0, 0.36f, 0)), V3(0.36f, 0.2f, 0.28f), white, M_PLAIN);
    M.box(m4trans(V3(0, 0.58f, 0)), V3(0.34f, 0.04f, 0.27f), hexc(0xd8d8d2), M_PLAIN);
    M.box(m4trans(V3(0, 0.18f, 0)), V3(0.33f, 0.04f, 0.26f), gray, M_PLAIN);
    for (int i = 0; i < 3; i++) for (int s = -1; s <= 1; s += 2) M.limb(V3(-0.25f + i * 0.25f, 0.1f, s * 0.26f), V3(-0.25f + i * 0.25f, 0.1f, s * 0.33f), 0.1f, 0.1f, dark, M_PLAIN, 10);
    M.box(m4trans(V3(0.365f, 0.42f, 0)), V3(0.01f, 0.07f, 0.2f), dark, M_PLAIN);
    M.limb(V3(-0.28f, 0.6f, 0.2f), V3(-0.28f, 1.55f, 0.2f), 0.008f, 0.008f, gray, M_METAL, 4);
    M.tri(V3(-0.28f, 1.55f, 0.2f), V3(-0.28f, 1.38f, 0.2f), V3(-0.05f, 1.47f, 0.2f), orange, M_PLAIN);
    Frame F(V3(0, 0.3f, 0.281f), V3(0, 0, 1));
    fquadUV(M, F, -0.3f, 0, 0.3f, 0.08f, 0.0f, rgb(1, 1, 1), g_uv.botDecal);
    Frame F2(V3(0, 0.3f, -0.281f), V3(0, 0, -1));
    fquadUV(M, F2, -0.3f, 0, 0.3f, 0.08f, 0.0f, rgb(1, 1, 1), g_uv.botDecal);
}
static void buildBoatMeshes() {
    Mesh& F = g_meshFerry;
    F.box(m4trans(V3(0, 1.0f, 0)), V3(22, 2.0f, 6), hexc(0xf2f2f2), M_PLAIN);
    F.box(m4trans(V3(0, -0.4f, 0)), V3(21, 0.6f, 5.6f), hexc(0x1d3c6e), M_PLAIN);
    F.box(m4trans(V3(0, 4.0f, 0)), V3(14, 1.1f, 5.2f), hexc(0xf6f6f6), M_PLAIN);
    for (int s = -1; s <= 1; s += 2) F.quad(V3(-13, 3.4f, s * 5.21f), V3(13, 3.4f, s * 5.21f), V3(13, 4.6f, s * 5.21f), V3(-13, 4.6f, s * 5.21f), rgb(0.3f, 0.4f, 0.5f), M_GLASS);
    F.box(m4trans(V3(4, 6.0f, 0)), V3(4, 1.0f, 3.5f), hexc(0xf6f6f6), M_PLAIN);
    F.cyl(m4trans(V3(-2, 5.0f, 0)), 0.8f, 0.7f, 3.5f, 10, hexc(0xc0392b), M_PLAIN);
    Mesh& S = g_meshSail;
    S.box(m4trans(V3(0, 0.3f, 0)), V3(4, 0.5f, 1.2f), hexc(0xffffff), M_PLAIN);
    S.limb(V3(0.5f, 0.6f, 0), V3(0.5f, 9.f, 0), 0.06f, 0.05f, hexc(0x999999), M_METAL, 6);
    S.tri(V3(0.6f, 1.2f, 0), V3(0.6f, 8.8f, 0), V3(-3.2f, 1.2f, 0), hexc(0xfafafa), M_PLAIN);
    S.tri(V3(0.4f, 8.5f, 0), V3(3.6f, 0.9f, 0), V3(0.4f, 1.0f, 0), hexc(0xf0f4ff), M_PLAIN);
}

static void initVehicles() {
    buildCarMesh(g_meshRobotaxi, hexc(0xf5f6f7), 2);
    buildCableCarMesh(g_meshCableCar); buildStreetcarMesh(g_meshStreetcar); buildBotMesh(g_meshBot); buildBoatMeshes();
    auto P = [](float x, float z) { return V3(x, 0, z); };
    std::vector<V3> p1 = roundPath({P(130, 248.5f), P(3.5f, 248.5f), P(3.5f, 19.5f), P(130, 19.5f)}, 5.f);
    std::vector<V3> p2 = roundPath({P(130, 12.5f), P(-3.5f, 12.5f), P(-3.5f, 255.5f), P(130, 255.5f)}, 5.f);
    std::vector<V3> p3 = {P(-130, 19.5f), P(130, 19.5f)};
    std::vector<V3> p4 = {P(130, 12.5f), P(-130, 12.5f)};
    struct Init { std::vector<V3>* p; float u; };
    Init inits[] = {{&p1, 20}, {&p1, 210}, {&p2, 60}, {&p2, 260}, {&p3, 30}, {&p3, 150}, {&p4, 70}, {&p4, 190}};
    for (auto& in : inits) {
        Vehicle v; v.type = VT_ROBOTAXI; vehSetPath(v, *in.p); v.u = in.u; v.maxSpeed = g_rng.r(8.5f, 10.5f); v.speed = v.maxSpeed;
        v.hl = 2.3f; v.hw = 0.95f; v.height = 1.55f; v.lidar = g_rng.r(0, 6); g_veh.push_back(v);
    }
    Vehicle cc; cc.type = VT_CABLECAR; vehSetPath(cc, {P(0, 30), P(0, 246)}); cc.pingpong = true; cc.u = 40; cc.maxSpeed = 4.5f; cc.hl = 4.4f; cc.hw = 1.3f; cc.height = 3.2f; g_veh.push_back(cc);
    Vehicle sc; sc.type = VT_STREETCAR; vehSetPath(sc, {P(-120, 16), P(120, 16)}); sc.pingpong = true; sc.u = 60; sc.maxSpeed = 6.f; sc.hl = 7.0f; sc.hw = 1.3f; sc.height = 3.1f; g_veh.push_back(sc);
}

// ---------------------------------------------------------------------------
//  Pedestrians, delivery bots, birds, hydrants, letters, boats
// ---------------------------------------------------------------------------
struct WalkRegion { float x0, x1, z0, z1; };
static const WalkRegion g_regions[] = {
    {-27, 47, -13, 4}, {-55, 66, -68.5f, -53}, {-10.2f, -7.8f, 30, 240}, {7.8f, 10.2f, 30, 240}, {-90, 90, 24.6f, 26.6f}, {-25, 18, -49, -31}};
enum PedState { PS_WALK = 0, PS_IDLE, PS_DODGE, PS_DOWN, PS_UP, PS_CHEER };
struct Ped {
    V3 pos, target, vel; float yaw = 0, speed = 1.3f, phase = 0; int type = 0, region = 0, state = PS_WALK; float stateT = 0;
    Look look; float height = 1.f; std::string bubble; float bubbleT = 0; float fall = 0; V3 knockDir; float chatCool = 0;
};
static std::vector<Ped> g_peds;
struct PedRS { V3 pos; float yaw, phase, fall; int state; float stateT; V3 knockDir; };
static std::vector<PedRS> g_pedRS;

static V3 randomInRegion(int r, Rng& R) {
    const WalkRegion& g = g_regions[r];
    for (int tries = 0; tries < 20; tries++) {
        float x = R.r(g.x0, g.x1), z = R.r(g.z0, g.z1);
        if (r == 2 || r == 3) { /* hill sidewalks: skip intersections */ bool bad = false; for (float c : CROSS_C) if (std::fabs(z - c) < 11) bad = true; if (bad) continue; }
        float y = terrainH(x, z);
        if (!blockedAt(x, z, y, 0.3f) && !inPit(x, z)) return V3(x, groundAt(x, z, y + 0.5f).h, z);
    }
    return V3((g.x0 + g.x1) / 2, terrainH((g.x0 + g.x1) / 2, (g.z0 + g.z1) / 2), (g.z0 + g.z1) / 2);
}
static const char* PED_AMBIENT[] = {"OUR SERIES A JUST CLOSED!", "IS THAT CAR DRIVING ITSELF?", "FOG'S ROLLING IN...", "BOBA RUN?", "MY AGENT BOOKED THIS WALK",
    "SOURDOUGH OR MATCHA?", "KARL IS BACK!", "I PROMPTED MY LUNCH", "THE VIEW THO", "WAIT, WHERE'S MY SCOOTER?"};
static const char* PED_CHEER[] = {"SICK!!", "YOOOO!", "THAT WAS GNARLY!", "POST THAT ON THE FEED!", "10/10 WOULD FILM AGAIN", "FILMING THIS!", "WHAT A LINE!", "HOLY KICKFLIP!"};
static const char* PED_YELL[] = {"HEY! WATCH IT!", "MY OAT LATTE!!", "BRO, REALLY?!", "I'M CALLING 311!", "MY CAMERA!", "NOT COOL, DUDE!"};
static const char* SKATER_LINES[] = {"NICE LINE!", "SKATE OR DIE(T)!", "SESH LATER?", "THAT HUBBA THO"};

static void initPeds() {
    Rng R(5150u);
    int counts[] = {7, 5, 4, 4, 4, 3};
    uint32_t shirts[] = {0x2d3436, 0xe17055, 0x0984e3, 0x00b894, 0xfdcb6e, 0x6c5ce7, 0xd63031, 0xdfe6e9, 0x55efc4, 0xfab1a0, 0x636e72, 0xff7675};
    uint32_t pants[] = {0x2d3436, 0x34495e, 0x7f8c8d, 0x1e3799, 0x6d4c41, 0xbdc3c7, 0x222f3e};
    uint32_t skins[] = {0xf1c27d, 0xe0ac69, 0xc68642, 0x8d5524, 0xffdbac, 0x6b4423};
    uint32_t hairs[] = {0x1b1b1b, 0x3e2723, 0x6d4c41, 0xd4a017, 0xb71c1c, 0x9e9e9e, 0x212121};
    for (int r = 0; r < 6; r++) for (int k = 0; k < counts[r]; k++) {
        Ped p; p.region = r; p.pos = randomInRegion(r, R); p.target = randomInRegion(r, R);
        p.type = R.i(3); if (r == 1 && R.chance(0.5f)) p.type = 1;
        p.look.skin = hexc(skins[R.i(6)]); p.look.shirt = hexc(shirts[R.i(12)]); p.look.pants = hexc(pants[R.i(7)]);
        p.look.shoes = hexc(R.chance(0.5f) ? 0xf5f5f5 : 0x2d2d2d); p.look.hair = hexc(hairs[R.i(7)]); p.look.longHair = R.chance(0.4f);
        p.look.hat = hexc(shirts[R.i(12)]);
        if (p.type == 0) { p.look.acc = R.chance(0.5f) ? 5 : 0; p.look.hatType = 0; }
        if (p.type == 1) { p.look.hatType = R.chance(0.6f) ? 3 : 1; p.look.shirt = hexc(R.chance(0.5f) ? 0xffeaa7 : 0x81ecec); }
        if (p.type == 2) { p.look.hatType = R.chance(0.5f) ? 2 : 1; p.look.hoodie = true; }
        p.height = R.r(0.92f, 1.06f); p.speed = R.r(1.1f, 1.5f); p.phase = R.r(0, 6); p.chatCool = R.r(5, 30);
        g_peds.push_back(p);
    }
}

struct Bot { V3 a, b; float u = 0; int dir = 1; V3 pos; float yaw = 0; int state = 0; float t = 0, tip = 0, beepCool = 0, speed = 1.1f; bool hopTagged = false; std::string bubble; float bubbleT = 0; };
static std::vector<Bot> g_bots;
static void initBots() {
    auto add = [](V3 a, V3 b, float u) { Bot bt; bt.a = a; bt.b = b; bt.u = u; g_bots.push_back(bt); };
    add(V3(9.0f, 0, 32), V3(9.0f, 0, 84), 0.2f); add(V3(-60, 0, 25.6f), V3(-12, 0, 25.6f), 0.6f);
    add(V3(-50, 0, -64.5f), V3(60, 0, -64.5f), 0.4f); add(V3(-20, 0, -10.5f), V3(40, 0, -10.5f), 0.7f); add(V3(-9.0f, 0, 110), V3(-9.0f, 0, 166), 0.5f);
}

enum BirdState { BS_GROUND = 0, BS_FLEE, BS_RETURN, BS_CIRCLE };
struct Bird { V3 pos, home, vel; int type = 0, state = BS_GROUND; float t = 0, flap = 0, peck = 0, yaw = 0, scale = 1, hopT = 0; V3 circC; float circR = 20, circA = 0; };
static std::vector<Bird> g_birds;
static void initBirds() {
    Rng R(1717u);
    struct Fl { float x, z; int type, n; } fl[] = {{0, -8, 0, 9}, {-14, -24, 0, 7}, {30, -20, 0, 8}, {-3, -45, 0, 6}, {-20, -66, 1, 5}, {40, -64, 1, 5}, {8, 30.f, 0, 5}};
    for (auto& f : fl) for (int i = 0; i < f.n; i++) {
        Bird b; b.type = f.type; float x = f.x + R.r(-2.5f, 2.5f), z = f.z + R.r(-2.f, 2.f);
        b.home = V3(x, terrainH(x, z), z); b.pos = b.home; b.yaw = R.r(0, TAU); b.scale = R.r(0.9f, 1.1f) * (f.type ? 1.4f : 1.f); b.peck = R.r(0, 6);
        g_birds.push_back(b);
    }
    for (int i = 0; i < 7; i++) { Bird b; b.type = 1; b.state = BS_CIRCLE; b.circC = V3(R.r(-60, 60), R.r(14, 30), R.r(-140, -90)); b.circR = R.r(15, 35); b.circA = R.r(0, TAU); b.scale = 1.4f; b.pos = b.circC; g_birds.push_back(b); }
}

struct Geyser { int idx; float t; float cool; };
static std::vector<Geyser> g_geysers;
struct Letter { char c; V3 p; bool got = false; };
static std::vector<Letter> g_letters;
static void initLetters() {
    g_letters = {{'S', V3(0, hillH(214) + 2.4f, 214)}, {'K', V3(-34, PL + 1.0f + 2.1f, -24)}, {'A', V3(9, PL + 1.6f, -22)},
                 {'T', V3(31, PL + 0.9f + 1.7f, -40.5f)}, {'E', V3(52.6f, PL + 2.64f + 2.2f, -30)}};
}
struct Boat { int type; V3 p; float yaw, speed, minX, maxX, bob; };
static std::vector<Boat> g_boats;
static void initBoats() {
    g_boats.push_back({0, V3(-500, WATER_Y, -420), 0, 7.f, -900, 900, 0});
    g_boats.push_back({1, V3(-120, WATER_Y, -160), 0, 1.6f, -400, 300, 1});
    g_boats.push_back({1, V3(160, WATER_Y, -240), PI, 1.2f, -300, 400, 2});
    g_boats.push_back({1, V3(40, WATER_Y, -330), 0, 2.0f, -500, 500, 3});
}
static void buildStreetcarWires(Mesh& W) {
    V4 pole = hexc(0x3e4a4f), wire = hexc(0x222222);
    for (float x = -120; x <= 120; x += 30) {
        W.cyl(m4trans(V3(x, PL, 7.6f)), 0.12f, 0.1f, 6.4f, 8, pole, M_METAL);
        W.cyl(m4trans(V3(x, PL, 24.4f)), 0.12f, 0.1f, 6.4f, 8, pole, M_METAL);
        W.limb(V3(x, 6.3f, 7.6f), V3(x, 6.3f, 24.4f), 0.012f, 0.012f, wire, M_PLAIN, 3);
        addSolid(x - 0.15f, x + 0.15f, 7.45f, 7.75f, PL, 6.5f, 0, 0, SK_GENERIC);
    }
    W.limb(V3(-120, 5.45f, 16), V3(120, 5.45f, 16), 0.015f, 0.015f, wire, M_PLAIN, 3);
}

// ---------------------------------------------------------------------------
//  Entity simulation
// ---------------------------------------------------------------------------
struct SkaterInfo { V3 pos, vel; bool air = false, grounded = true, bailing = false; float speed = 0; bool popEvent = false; int onDyn = -1; };
static SkaterInfo g_sk;
static void skaterKnock(const char* why, const V3& push);   // forward (skater section)
static void awardGap(const char* name, int pts);             // forward
static void awardTrickBonus(const char* name, int pts);      // forward
static void hydroBoost(const V3& at);                        // forward
static int g_lastComboPts = 0;

static void bubbleSay(Ped& p, const std::string& s, float t = 2.6f) { p.bubble = s; p.bubbleT = t; }

static void updateVehicles(float dt) {
    g_dyn.clear();
    for (size_t i = 0; i < g_veh.size(); i++) {
        Vehicle& v = g_veh[i];
        V3 dir; V3 p = vehPathAt(v, v.u, &dir);
        if (v.pingpong && v.dir < 0) dir = -dir;
        V3 side = cross(dir, V3(0, 1, 0));
        v.target = v.maxSpeed;
        bool cautionNow = false;
        if (!g_sk.bailing) {
            V3 d = g_sk.pos - v.pos; float f = dot(d, dir), l = dot(d, side);
            float look = (v.type == VT_ROBOTAXI) ? 16.f : 12.f;
            if (f > v.hl * 0.6f && f < look + v.hl && std::fabs(l) < v.hw + 1.5f && d.y < 3.5f) {
                if (v.type == VT_ROBOTAXI) {
                    v.target = (f < v.hl + 8.f) ? 0.f : v.maxSpeed * clampf((f - v.hl - 8.f) / 8.f, 0, 1);
                    cautionNow = true;
                    if (!v.cautionChimed && v.chimeCool <= 0) { sfx(SFX_CHIME, 0.9f, 1.f, &v.pos); v.cautionChimed = true; v.chimeCool = 5.f; }
                } else {
                    v.target = (f < v.hl + 5) ? 0.f : v.maxSpeed * 0.5f;
                    if (v.bellCool <= 0) { sfx(v.type == VT_CABLECAR ? SFX_BELL : SFX_GONG, 1.f, 1.f, &v.pos); v.bellCool = 3.5f; }
                }
            } else v.cautionChimed = false;
        }
        for (size_t j = 0; j < g_veh.size(); j++) {
            if (j == i) continue;
            V3 d = g_veh[j].pos - v.pos; float f = dot(d, dir), l = dot(d, side);
            float minGap = v.hl + g_veh[j].hl + 2.5f;
            if (f > 0 && f < minGap + 8 && std::fabs(l) < 2.2f) v.target = std::min(v.target, v.maxSpeed * clampf((f - minGap) / 8.f, 0, 1));
        }
        if (v.stopT > 0) { v.stopT -= dt; v.target = 0; if (v.stopT <= 0 && v.type != VT_ROBOTAXI) sfx(v.type == VT_CABLECAR ? SFX_BELL : SFX_GONG, 1.f, 1.f, &v.pos); }
        float acc = (v.target > v.speed) ? 2.2f : 6.5f;
        float prev = v.speed;
        v.speed += clampf(v.target - v.speed, -acc * dt, acc * dt);
        v.brake = (v.speed < prev - 0.001f || v.speed < 0.3f) ? 1.f : 0.f;
        v.caution = approach(v.caution, cautionNow ? 1.f : 0.f, 6.f, dt);
        v.u += v.speed * dt * (float)v.dir;
        if (v.pingpong) {
            if (v.u > v.total) { v.u = v.total; v.dir = -1; v.stopT = 6.f; }
            if (v.u < 0) { v.u = 0; v.dir = 1; v.stopT = 6.f; }
        } else if (v.u > v.total) v.u -= v.total;
        v.chimeCool -= dt; v.bellCool -= dt; v.lidar += dt * 9.f;
        V3 np = vehPathAt(v, v.u, &dir); if (v.pingpong && v.dir < 0) dir = -dir;
        // smooth heading using lookahead
        V3 ahead = vehPathAt(v, v.u + 3.f * (float)v.dir, nullptr), behind = vehPathAt(v, v.u - 3.f * (float)v.dir, nullptr);
        V3 hd = flat(ahead - behind); if (len2(hd) > 0.01f) dir = norm(hd);
        float newYaw = std::atan2(dir.z, dir.x);
        float yawRate = wrapAngle(newYaw - v.yaw) / dt;
        if (len2(v.pos) == 0) yawRate = 0;
        v.yaw = newYaw;
        np.y = terrainH(np.x, np.z);
        float hf = terrainH(np.x + dir.x * v.hl * 0.8f, np.z + dir.z * v.hl * 0.8f), hb = terrainH(np.x - dir.x * v.hl * 0.8f, np.z - dir.z * v.hl * 0.8f);
        if (!isRoad(np.x + dir.x * v.hl * 0.8f, np.z + dir.z * v.hl * 0.8f)) hf -= PL;
        if (!isRoad(np.x - dir.x * v.hl * 0.8f, np.z - dir.z * v.hl * 0.8f)) hb -= PL;
        if (!isRoad(np.x, np.z)) np.y -= PL;
        v.pitch = std::atan2(hf - hb, v.hl * 1.6f);
        np.y = (hf + hb) * 0.5f;
        v.vel = (len2(v.pos) > 0) ? (np - v.pos) / dt : V3();
        if (len(v.vel) > 40) v.vel = V3();
        v.pos = np;
        DynBox b; b.c = v.pos; b.yaw = v.yaw; b.hl = v.hl; b.hw = v.hw; b.top = v.pos.y + v.height; b.vel = v.vel; b.yawRate = yawRate; b.owner = (int)i;
        b.landable = (v.type == VT_ROBOTAXI);
        g_dyn.push_back(b);
    }
    for (size_t i = 0; i < g_bots.size(); i++) {
        DynBox b; b.c = g_bots[i].pos; b.yaw = g_bots[i].yaw; b.hl = 0.36f; b.hw = 0.3f; b.top = g_bots[i].pos.y + (g_bots[i].state == 2 ? 0.35f : 0.62f);
        b.vel = V3(); b.yawRate = 0; b.owner = 1000 + (int)i; b.landable = false; g_dyn.push_back(b);
    }
}

static void updatePeds(float dt) {
    for (size_t i = 0; i < g_peds.size(); i++) {
        Ped& p = g_peds[i];
        p.stateT += dt; p.bubbleT -= dt; p.chatCool -= dt;
        V3 toSk = g_sk.pos - p.pos; float dsk = hlen(toSk);
        bool skNear = !g_sk.bailing && dsk < 1.2f && std::fabs(toSk.y) < 1.4f;
        if (p.state != PS_DOWN && p.state != PS_UP && skNear && g_sk.speed > 2.0f) {
            p.state = PS_DOWN; p.stateT = 0; p.knockDir = norm(flat(g_sk.vel)); if (len2(flat(g_sk.vel)) < 0.01f) p.knockDir = norm(flat(-toSk));
            bubbleSay(p, PED_YELL[g_rng.i(NCOL(PED_YELL))], 3.f); sfx(SFX_YELL, 1.f, p.look.longHair ? 1.25f : 0.9f, &p.pos);
            if (g_sk.speed > 5.5f) skaterKnock("PEDESTRIAN COLLISION", p.knockDir * -2.f);
            continue;
        }
        switch (p.state) {
        case PS_WALK: case PS_DODGE: {
            if (p.state == PS_WALK && !g_sk.bailing && dsk < 6.f && g_sk.speed > 3.f) {
                V3 rel = norm(flat(g_sk.vel)); float approaching = dot(norm(flat(-toSk)), rel);
                if (approaching > 0.6f) {
                    p.state = PS_DODGE; p.stateT = 0;
                    V3 sideV = cross(rel, V3(0, 1, 0)); float s = dot(flat(-toSk), sideV) >= 0 ? 1.f : -1.f;
                    p.target = p.pos + sideV * (2.2f * s); p.target.y = p.pos.y;
                    if (g_rng.chance(0.3f)) bubbleSay(p, g_rng.chance(0.5f) ? "WHOA!" : "COMING THROUGH!", 1.5f);
                }
            }
            V3 d = flat(p.target - p.pos); float dl = len(d);
            float spd = p.state == PS_DODGE ? 3.2f : p.speed;
            if (dl < 0.4f || (p.state == PS_DODGE && p.stateT > 1.0f)) {
                if (p.state == PS_DODGE) { p.state = PS_WALK; p.stateT = 0; }
                if (g_rng.chance(0.3f)) { p.state = PS_IDLE; p.stateT = 0; }
                p.target = randomInRegion(p.region, g_rng);
            } else {
                V3 step = d / dl * (spd * dt); V3 np = p.pos + step;
                float gy = groundAt(np.x, np.z, p.pos.y + 0.45f).h;
                if (blockedAt(np.x, np.z, p.pos.y, 0.35f) || std::fabs(gy - p.pos.y) > 0.45f) p.target = randomInRegion(p.region, g_rng);
                else { p.pos = np; p.pos.y = gy; }
                float ty = std::atan2(d.z, d.x); p.yaw += wrapAngle(ty - p.yaw) * std::min(1.f, dt * 8.f);
                p.phase += dt * spd * 4.2f;
            }
            if (p.chatCool < 0 && dsk < 30) { p.chatCool = g_rng.r(18, 45); bubbleSay(p, p.type == 2 ? SKATER_LINES[g_rng.i(4)] : PED_AMBIENT[g_rng.i(NCOL(PED_AMBIENT))]); }
        } break;
        case PS_IDLE:
            if (p.type == 1 && dsk < 18) { float ty = std::atan2(toSk.z, toSk.x); p.yaw += wrapAngle(ty - p.yaw) * std::min(1.f, dt * 3.f);
                if (std::fmod(p.stateT, 1.6f) < dt) { emit(p.pos + V3(std::cos(p.yaw) * 0.3f, 1.55f * p.height, std::sin(p.yaw) * 0.3f), V3(), 0.12f, 0.25f, rgb(1, 1, 1, 1), PM_ADD); sfx(SFX_SHUTTER, 0.4f, 1.f, &p.pos); } }
            if (p.stateT > 3.5f) { p.state = PS_WALK; p.stateT = 0; }
            break;
        case PS_DOWN:
            p.fall = std::min(1.f, p.fall + dt * 3.f);
            if (p.stateT > 2.8f) { p.state = PS_UP; p.stateT = 0; }
            break;
        case PS_UP:
            p.fall = std::max(0.f, p.fall - dt * 1.5f);
            if (p.fall <= 0) { p.state = PS_WALK; p.stateT = 0; }
            break;
        case PS_CHEER:
            if (p.stateT > 2.4f) { p.state = PS_WALK; p.stateT = 0; }
            { float ty = std::atan2(toSk.z, toSk.x); p.yaw += wrapAngle(ty - p.yaw) * std::min(1.f, dt * 5.f); }
            break;
        }
    }
}
static void pedsCheer(int pts) {
    int n = 0;
    for (auto& p : g_peds) {
        if (p.state == PS_DOWN || p.state == PS_UP) continue;
        if (hlen(p.pos - g_sk.pos) < 28.f) { p.state = PS_CHEER; p.stateT = g_rng.r(-0.3f, 0.f); if (n < 3 || g_rng.chance(0.3f)) bubbleSay(p, PED_CHEER[g_rng.i(NCOL(PED_CHEER))]); n++; }
    }
    if (n > 0) sfx(SFX_CHEER, std::min(1.f, 0.4f + n * 0.15f + pts / 20000.f), 1.f, &g_sk.pos);
}

static void updateBots(float dt) {
    for (auto& b : g_bots) {
        b.bubbleT -= dt; b.beepCool -= dt;
        V3 a(b.a.x, 0, b.a.z), c(b.b.x, 0, b.b.z); float L = len(c - a);
        V3 dir = norm(c - a) * (float)b.dir;
        V3 toSk = g_sk.pos - b.pos; float dsk = hlen(toSk);
        if (b.state == 2) { // tipped
            b.t += dt; b.tip = std::min(1.f, b.tip + dt * 5.f);
            if (b.t < 0.8f && g_rng.chance(0.5f)) emit(b.pos + V3(0, 0.3f, 0), V3(g_rng.r(-2, 2), g_rng.r(1, 4), g_rng.r(-2, 2)), 0.4f, 0.03f, rgb(1, 0.8f, 0.3f), PM_ADD, 9.8f);
            if (b.t > 4.5f) { b.tip = std::max(0.f, b.tip - dt * 2.f); if (b.tip <= 0) { b.state = 0; b.t = 0; b.bubble = "REROUTING..."; b.bubbleT = 2.f; } }
        } else {
            bool airOver = g_sk.air && dsk < 0.9f && toSk.y > 0.3f && toSk.y < 2.2f;
            if (airOver && !b.hopTagged) { b.hopTagged = true; awardGap("BOT HIPPIE HOP", 450); b.state = 2; b.t = 0; b.tip = 0; sfx(SFX_BOTSAD, 1.f, 1.f, &b.pos); b.bubble = "BEEP?! BOOP!!"; b.bubbleT = 2.2f; continue; }
            if (!g_sk.air) b.hopTagged = false;
            if (!g_sk.bailing && dsk < 0.75f && std::fabs(toSk.y) < 0.8f && g_sk.speed > 1.5f) {
                b.state = 2; b.t = 0; sfx(SFX_BOTSAD, 1.f, 1.f, &b.pos); b.bubble = "ERROR 418: TIPPED"; b.bubbleT = 2.5f;
                for (int k = 0; k < 25; k++) emit(b.pos + V3(0, 0.3f, 0), V3(g_rng.r(-3, 3), g_rng.r(1, 5), g_rng.r(-3, 3)), 0.5f, 0.035f, rgb(1, 0.75f, 0.25f), PM_ADD, 9.8f);
                if (g_sk.speed > 6) skaterKnock("BOT BUMP", V3());
                continue;
            }
            if (dsk < 3.5f && !g_sk.bailing) {
                b.state = 1;
                if (b.beepCool <= 0) { sfx(SFX_BOTBEEP, 0.8f, 1.f, &b.pos); b.beepCool = 1.6f; if (g_rng.chance(0.4f)) { b.bubble = g_rng.chance(0.5f) ? "BEEP BEEP! PEDESTRIAN?" : "YIELDING TO HUMAN"; b.bubbleT = 1.8f; } }
            } else b.state = 0;
            if (b.state == 0) {
                b.u += b.dir * b.speed * dt / std::max(L, 1.f);
                if (b.u > 1) { b.u = 1; b.dir = -1; } if (b.u < 0) { b.u = 0; b.dir = 1; }
            }
            float ty = std::atan2(dir.z, dir.x); b.yaw += wrapAngle(ty - b.yaw) * std::min(1.f, dt * 4.f);
        }
        V3 p = lerp3(a, c, b.u); p.y = groundAt(p.x, p.z, terrainH(p.x, p.z) + 0.4f).h; b.pos = p;
    }
}

static void scatterBird(Bird& b, const V3& from) {
    if (b.state != BS_GROUND && b.state != BS_RETURN) return;
    V3 away = norm(flat(b.pos - from) + V3(g_rng.r(-0.5f, 0.5f), 0, g_rng.r(-0.5f, 0.5f)));
    b.vel = away * g_rng.r(3, 6) + V3(0, g_rng.r(3.5f, 6.f), 0); b.state = BS_FLEE; b.t = 0;
}
static void updateBirds(float dt) {
    // scatter triggers per flock: any bird close to the skater scares neighbours too
    bool popped = g_sk.popEvent;
    for (auto& b : g_birds) {
        if (b.state != BS_GROUND && b.state != BS_RETURN) continue;
        float d = hlen(b.pos - g_sk.pos);
        if ((d < 5.5f && g_sk.speed > 2.5f) || (popped && d < 10.f) || (d < 2.0f)) {
            int scared = 0;
            for (auto& o : g_birds) if (o.type == b.type && hlen(o.pos - b.pos) < 6.f && (o.state == BS_GROUND || o.state == BS_RETURN)) { scatterBird(o, g_sk.pos); scared++; }
            if (scared) sfx(b.type == 0 ? SFX_PIGEON : SFX_GULL, std::min(1.f, 0.5f + scared * 0.08f), g_rng.r(0.9f, 1.1f), &b.pos);
        }
    }
    for (auto& b : g_birds) {
        b.t += dt;
        switch (b.state) {
        case BS_GROUND: {
            b.peck += dt * (2.f + (b.type ? 0.f : 2.f));
            b.hopT -= dt;
            if (b.hopT < 0) { b.hopT = g_rng.r(0.6f, 2.5f); b.yaw += g_rng.r(-1.2f, 1.2f); }
            V3 f(std::cos(b.yaw), 0, std::sin(b.yaw));
            if (hlen(b.pos + f * 0.02f - b.home) < 2.5f && std::fmod(b.peck, 3.f) < 1.f) b.pos += f * (0.25f * dt);
            b.pos.y = terrainH(b.pos.x, b.pos.z); b.flap = 0;
        } break;
        case BS_FLEE:
            b.vel.y -= 1.5f * dt; b.vel.y = std::max(b.vel.y, 0.5f);
            b.pos += b.vel * dt; b.flap += dt * (b.type ? 9.f : 16.f);
            b.yaw = std::atan2(b.vel.z, b.vel.x);
            if (b.t > g_rng.r(4.5f, 7.f)) { b.state = BS_RETURN; b.t = 0; }
            break;
        case BS_RETURN: {
            V3 d = b.home - b.pos; float dl = len(d);
            V3 want = d / std::max(dl, 0.01f) * std::min(5.f, dl * 1.2f + 0.5f);
            b.vel = lerp3(b.vel, want, std::min(1.f, dt * 1.5f));
            b.pos += b.vel * dt; b.flap += dt * (dl > 2 ? 10.f : 18.f);
            if (len2(flat(b.vel)) > 0.01f) b.yaw = std::atan2(b.vel.z, b.vel.x);
            if (dl < 0.15f) { b.state = BS_GROUND; b.pos = b.home; }
        } break;
        case BS_CIRCLE:
            b.circA += dt * 6.f / b.circR;
            b.pos = b.circC + V3(std::cos(b.circA) * b.circR, std::sin(b.circA * 0.7f) * 2.f, std::sin(b.circA) * b.circR);
            b.yaw = b.circA + PI * 0.5f; b.flap += dt * 3.f;
            if (g_rng.chance(dt * 0.02f)) sfx(SFX_GULL, 0.25f, g_rng.r(0.9f, 1.2f), &b.pos);
            break;
        }
    }
}

static void updateProps(float dt) {
    // hydrants: geysers
    for (size_t i = 0; i < g_hydrantPos.size(); i++) {
        V3 h = g_hydrantPos[i];
        Geyser* gz = nullptr;
        for (auto& g : g_geysers) if (g.idx == (int)i) gz = &g;
        V3 d = g_sk.pos - h; float dh = hlen(d);
        bool trigger = !g_sk.bailing && ((dh < 0.6f && d.y < 0.9f && g_sk.speed > 1.0f) || (g_sk.air && dh < 1.1f && d.y > 0.4f && d.y < 2.5f));
        if (trigger && (!gz || gz->cool <= 0)) {
            if (!gz) { g_geysers.push_back({(int)i, 0, 0}); gz = &g_geysers.back(); }
            if (gz->t <= 0) { gz->t = 7.f; gz->cool = 12.f; sfx(SFX_GEYSER, 1.f, 1.f, &h); awardTrickBonus("HYDRANT BUST", 250); }
        }
    }
    for (size_t k = 0; k < g_geysers.size();) {
        Geyser& g = g_geysers[k];
        V3 h = g_hydrantPos[g.idx];
        if (g.t > 0) {
            g.t -= dt;
            float str = std::min(1.f, g.t / 1.5f);
            for (int n = 0; n < 6; n++)
                emit(h + V3(g_rng.r(-0.1f, 0.1f), 0.7f, g_rng.r(-0.1f, 0.1f)), V3(g_rng.r(-0.8f, 0.8f), g_rng.r(10, 15) * str, g_rng.r(-0.8f, 0.8f)), 1.4f, g_rng.r(0.12f, 0.28f), rgb(0.85f, 0.92f, 1.f, 0.55f), PM_SOFT, 9.8f, 0.3f, 0.3f);
            V3 d = g_sk.pos - h;
            if (hlen(d) < 1.0f && d.y > -0.2f && d.y < 6.f * str) hydroBoost(h);
        }
        g.cool -= dt;
        if (g.t <= 0 && g.cool <= 0) { g = g_geysers.back(); g_geysers.pop_back(); } else k++;
    }
    // steam vents
    for (auto& s : g_steamPos)
        if (g_rng.chance(dt * 9.f)) emit(s + V3(g_rng.r(-0.3f, 0.3f), 0.05f, g_rng.r(-0.3f, 0.3f)), V3(g_rng.r(-0.2f, 0.2f) + 0.3f, g_rng.r(0.6f, 1.2f), g_rng.r(-0.2f, 0.2f)), g_rng.r(2.5f, 4.f), g_rng.r(0.35f, 0.6f), rgb(0.92f, 0.92f, 0.94f, 0.35f), PM_SOFT, -0.05f, 0.25f, 0.45f);
    // fountain spray
    {
        V3 fc(9, PL - PIT_D + 2.1f, -22);
        for (int n = 0; n < 3; n++) { float a = g_rng.r(0, TAU); emit(fc, V3(std::cos(a) * 0.6f, g_rng.r(2.2f, 3.0f), std::sin(a) * 0.6f), 1.0f, 0.07f, rgb(0.8f, 0.9f, 1.f, 0.5f), PM_SOFT, 9.8f, 0.1f); }
    }
    // puddles
    for (auto& p : g_puddles) {
        p.cool -= dt;
        if (!g_sk.air && !g_sk.bailing && g_sk.speed > 2.f && hlen(g_sk.pos - p.c) < p.r && std::fabs(g_sk.pos.y - p.c.y) < 0.3f && p.cool <= 0) {
            p.cool = 0.5f; sfx(SFX_SPLASH, std::min(1.f, g_sk.speed / 10.f), 1.f, &p.c);
            for (int n = 0; n < 30; n++) emit(g_sk.pos + V3(0, 0.05f, 0), V3(g_rng.r(-1.5f, 1.5f) + g_sk.vel.x * 0.2f, g_rng.r(1.5f, 3.5f), g_rng.r(-1.5f, 1.5f) + g_sk.vel.z * 0.2f), 0.6f, 0.05f, rgb(0.7f, 0.8f, 0.9f, 0.7f), PM_SOFT, 9.8f);
        }
        for (auto& v : g_veh) if (v.speed > 3 && hlen(v.pos - p.c) < p.r + 0.5f && p.cool <= 0) {
            p.cool = 0.8f; for (int n = 0; n < 20; n++) emit(p.c + V3(0, 0.05f, 0), V3(g_rng.r(-2, 2), g_rng.r(1, 3), g_rng.r(-2, 2)), 0.6f, 0.06f, rgb(0.7f, 0.8f, 0.9f, 0.6f), PM_SOFT, 9.8f);
            sfx(SFX_SPLASH, 0.6f, 0.8f, &p.c);
        }
    }
    // boats
    for (auto& b : g_boats) {
        b.p.x += std::cos(b.yaw) * b.speed * dt;
        if (b.p.x > b.maxX) b.yaw = PI; if (b.p.x < b.minX) b.yaw = 0;
        b.bob += dt;
    }
}

// ---------------------------------------------------------------------------
//  Entity rendering into the dynamic mesh
// ---------------------------------------------------------------------------
static void walkJoints(Joints& J, const V3& pos, float yaw, float phase, float h, float amp, int pose, float t) {
    V3 up(0, 1, 0), f(std::cos(yaw), 0, std::sin(yaw)), s = cross(f, up);
    float bob = std::fabs(std::sin(phase)) * 0.04f * amp;
    float jump = 0;
    if (pose == PS_CHEER) jump = std::max(0.f, std::sin(t * 9.f)) * 0.18f;
    J.pelvis = pos + up * ((0.95f + bob + jump) * h);
    J.chest = J.pelvis + up * (0.45f * h) + f * 0.02f;
    J.neck = J.chest + up * (0.1f * h); J.head = J.neck + up * (0.14f * h);
    J.fwd = f; J.up = up;
    for (int i = 0; i < 2; i++) {
        float sg = i == 0 ? -1.f : 1.f;
        J.sh[i] = J.chest + s * (0.19f * sg * h) - up * 0.02f;
        J.hip[i] = J.pelvis + s * (0.1f * sg * h);
        float a = std::sin(phase + (i ? PI : 0.f)) * 0.5f * amp;
        float bend = std::max(0.f, std::sin(phase + (i ? PI : 0.f) + 1.2f)) * 0.7f * amp;
        J.kn[i] = J.hip[i] + (f * std::sin(a) - up * std::cos(a)) * (0.45f * h);
        J.an[i] = J.kn[i] + (f * std::sin(a - bend) - up * std::cos(a - bend)) * (0.44f * h);
        if (jump > 0) { J.kn[i] += f * 0.1f; }
        J.toe[i] = J.an[i] + f * 0.17f - up * 0.03f;
        float aa = -std::sin(phase + (i ? PI : 0.f)) * 0.45f * amp;
        J.el[i] = J.sh[i] + (f * std::sin(aa) - up * std::cos(aa)) * (0.28f * h) + s * (0.03f * sg);
        J.ha[i] = J.el[i] + (f * std::sin(aa + 0.3f) - up * std::cos(aa + 0.3f)) * (0.26f * h);
        if (pose == PS_CHEER) { J.el[i] = J.sh[i] + (up * 0.9f + s * (0.35f * sg)) * (0.28f * h); J.ha[i] = J.el[i] + (up + s * (0.2f * sg) + f * 0.1f * std::sin(t * 12 + i)) * (0.27f * h); }
    }
}
static void rotateJoints(Joints& J, const V3& pivot, const Q& q) {
    V3* pts[] = {&J.head, &J.neck, &J.chest, &J.pelvis, &J.sh[0], &J.sh[1], &J.el[0], &J.el[1], &J.ha[0], &J.ha[1], &J.hip[0], &J.hip[1], &J.kn[0], &J.kn[1], &J.an[0], &J.an[1], &J.toe[0], &J.toe[1]};
    for (V3* p : pts) *p = pivot + qrot(q, *p - pivot);
    J.fwd = qrot(q, J.fwd); J.up = qrot(q, J.up);
}

static void drawPeds(Mesh& D) {
    for (size_t i = 0; i < g_pedRS.size() && i < g_peds.size(); i++) {
        const PedRS& rs = g_pedRS[i]; const Ped& p = g_peds[i];
        if (len2(rs.pos - g_camPos) > 160.f * 160.f) continue;
        Joints J; int pose = rs.state;
        float amp = (pose == PS_WALK) ? 1.f : (pose == PS_DODGE ? 1.4f : 0.f);
        walkJoints(J, rs.pos, rs.yaw, rs.phase, p.height, amp, pose, rs.stateT);
        V3 f = J.fwd, s = cross(f, J.up);
        // accessories in hands
        if (pose == PS_IDLE && p.type == 1) { // photo pose
            for (int k = 0; k < 2; k++) { J.el[k] = J.sh[k] + f * 0.2f - J.up * 0.12f + s * (k ? -0.05f : 0.05f); J.ha[k] = J.chest + f * 0.32f + J.up * 0.12f + s * (k ? 0.06f : -0.06f); }
        }
        if (pose == PS_IDLE && p.type == 0) { J.el[1] = J.sh[1] + f * 0.1f - J.up * 0.22f; J.ha[1] = J.chest + f * 0.28f + J.up * 0.05f; }
        if (rs.fall > 0) {
            V3 axis = cross(J.up, rs.knockDir); float ang = rs.fall * 1.45f;
            V3 piv = rs.pos;
            Q q = qaxis(axis, ang);
            rotateJoints(J, piv, q);
        }
        drawBody(D, J, p.look);
        if (p.type == 0) { V3 c = J.ha[1] + J.up * 0.02f; D.cyl(m4trans(c - V3(0, 0.07f, 0)), 0.04f, 0.05f, 0.15f, 8, rgb(0.95f, 0.95f, 0.95f, 1), M_PLAIN); D.cyl(m4trans(c + V3(0, 0.08f, 0)), 0.052f, 0.05f, 0.02f, 8, hexc(0x6b8e23), M_PLAIN); D.limb(c + V3(0, 0.09f, 0), c + V3(0.02f, 0.18f, 0), 0.006f, 0.006f, hexc(0x2ecc71), M_PLAIN, 4); }
        if (p.type == 1) { V3 c = (pose == PS_IDLE) ? (J.ha[0] + J.ha[1]) * 0.5f + f * 0.05f : J.chest + f * 0.13f - J.up * 0.1f; D.box(m4basis(f, J.up, s, c), V3(0.05f, 0.06f, 0.09f), hexc(0x222222), M_PLAIN); D.cyl(m4basis(J.up, f, s, c + f * 0.04f) * m4rotZ(-PI / 2), 0.03f, 0.03f, 0.06f, 8, hexc(0x111111), M_METAL); }
        if (p.type == 2) { V3 c = J.ha[0] + J.up * 0.05f; D.box(m4basis(J.up, f, s, c + J.up * 0.1f), V3(0.4f, 0.1f, 0.012f), hexc(0x8e44ad), M_PLAIN); }
    }
}
static void drawVehicles(Mesh& D) {
    for (size_t i = 0; i < g_vehRS.size(); i++) {
        const VehRS& v = g_vehRS[i];
        if (len2(v.pos - g_camPos) > 260.f * 260.f) continue;
        V3 f(std::cos(v.yaw), 0, std::sin(v.yaw));
        V3 X = norm(f * std::cos(v.pitch) + V3(0, std::sin(v.pitch), 0)); V3 Z = norm(cross(X, V3(0, 1, 0))); V3 Y = cross(Z, X);
        M4 m = m4basis(X, Y, Z, v.pos);
        if (v.type == VT_ROBOTAXI) {
            D.append(g_meshRobotaxi, m);
            // ROBOCAB decal
            Frame dl(m4pt(m, V3(0, 0.62f, -0.93f)), -Z); fquadUV(D, dl, -0.8f, -0.12f, 0.8f, 0.18f, 0.0f, rgb(1, 1, 1), g_uv.robocab);
            Frame dr(m4pt(m, V3(0, 0.62f, 0.93f)), Z); fquadUV(D, dr, -0.8f, -0.12f, 0.8f, 0.18f, 0.0f, rgb(1, 1, 1), g_uv.robocab);
            // spinning lidar dome
            V3 dome = m4pt(m, V3(-0.15f, 1.75f, 0));
            D.cyl(m4basis(X, Y, Z, dome), 0.22f, 0.2f, 0.16f, 12, hexc(0x15171a), M_METAL);
            float a = v.lidar;
            V3 dx(std::cos(a), 0, std::sin(a)); V3 rd = norm(X * dx.x + Z * dx.z);
            D.box(m4basis(rd, Y, cross(rd, Y), dome + Y * 0.08f + rd * 0.17f), V3(0.03f, 0.05f, 0.06f), hexc(0x2ef0ff), M_EMIT);
            D.box(m4basis(rd, Y, cross(rd, Y), dome + Y * 0.08f - rd * 0.17f), V3(0.03f, 0.05f, 0.06f), hexc(0x2ef0ff), M_EMIT);
            D.cyl(m4basis(X, Y, Z, dome + Y * 0.16f), 0.19f, 0.12f, 0.1f, 12, hexc(0x0d0f12), M_GLASS);
            // LED status lightbar
            bool flash = v.caution > 0.3f && std::fmod(g_time * 4.f, 1.f) < 0.55f;
            V4 led = v.caution > 0.3f ? (flash ? hexc(0xffa21a) : hexc(0x5a3500)) : hexc(0x19e3ff);
            D.box(m4basis(X, Y, Z, m4pt(m, V3(0.55f, 1.56f, 0))), V3(0.03f, 0.03f, 0.55f), led, M_EMIT);
            D.box(m4basis(X, Y, Z, m4pt(m, V3(-0.95f, 1.56f, 0))), V3(0.03f, 0.03f, 0.55f), led, M_EMIT);
            D.box(m4basis(X, Y, Z, m4pt(m, V3(2.31f, 0.86f, 0))), V3(0.01f, 0.025f, 0.7f), led, M_EMIT);
            if (v.brake > 0.5f) { D.box(m4basis(X, Y, Z, m4pt(m, V3(-2.32f, 0.74f, -0.65f))), V3(0.02f, 0.07f, 0.22f), hexc(0xff1010), M_EMIT); D.box(m4basis(X, Y, Z, m4pt(m, V3(-2.32f, 0.74f, 0.65f))), V3(0.02f, 0.07f, 0.22f), hexc(0xff1010), M_EMIT); }
        } else if (v.type == VT_CABLECAR) D.append(g_meshCableCar, m);
        else D.append(g_meshStreetcar, m);
    }
}
static void drawBots(Mesh& D) {
    for (auto& b : g_bots) {
        V3 f(std::cos(b.yaw), 0, std::sin(b.yaw)), s = cross(f, V3(0, 1, 0));
        M4 m = m4basis(f, V3(0, 1, 0), s, b.pos);
        if (b.tip > 0) { Q q = qaxis(f, b.tip * 1.5f); m = m4basis(qrot(q, f), qrot(q, V3(0, 1, 0)), qrot(q, s), b.pos + s * (0.3f * b.tip)); }
        D.append(g_meshBot, m);
        bool blink = std::fmod(g_time, 3.f) < 0.12f;
        V4 eye = b.state == 2 ? hexc(0xff3030) : (b.state == 1 ? hexc(0xffd000) : hexc(0x40ff9a));
        for (int k = -1; k <= 1; k += 2) D.box(m * m4trans(V3(0.375f, 0.43f, k * 0.08f)), V3(0.01f, blink ? 0.005f : 0.03f, 0.03f), eye, M_EMIT);
    }
}
static void drawBirds(Mesh& D) {
    for (auto& b : g_birds) {
        if (len2(b.pos - g_camPos) > 120.f * 120.f) continue;
        V3 f(std::cos(b.yaw), 0, std::sin(b.yaw)), u(0, 1, 0), s = cross(f, u);
        float sc = b.scale;
        bool fly = b.state != BS_GROUND;
        V4 body = b.type ? hexc(0xf4f4f4) : hexc(0x7d8590), wing = b.type ? hexc(0xa9b3bd) : hexc(0x5f6873);
        V3 c = b.pos + u * (0.1f * sc);
        float peck = (!fly && std::fmod(b.peck, 3.f) > 2.f) ? std::sin(b.peck * 12.f) * 0.5f + 0.5f : 0.f;
        D.ellipsoid(m4basis(f, u, s, c), V3(0.13f * sc, 0.075f * sc, 0.07f * sc), body, M_PLAIN, 7, 4);
        V3 head = c + f * (0.12f * sc) + u * ((0.07f - peck * 0.09f) * sc);
        D.ball(head, 0.045f * sc, b.type ? body : hexc(0x4b5a66), M_PLAIN, 6, 4);
        D.limb(head + f * 0.03f * sc, head + f * 0.07f * sc - u * 0.01f * sc, 0.012f * sc, 0.004f, b.type ? hexc(0xf1c40f) : hexc(0x333333), M_PLAIN, 4);
        if (!b.type) D.ball(head - f * 0.03f * sc - u * 0.03f * sc, 0.035f * sc, hexc(0x4f8a6b), M_PLAIN, 5, 3);
        D.tri(c - f * 0.1f * sc, c - f * 0.22f * sc + s * 0.04f * sc, c - f * 0.22f * sc - s * 0.04f * sc, wing, M_PLAIN);
        float flapA = fly ? std::sin(b.flap) * 0.9f : -0.1f;
        float span = (b.type ? 0.42f : 0.26f) * sc;
        for (int k = -1; k <= 1; k += 2) {
            V3 root = c + u * 0.03f * sc + s * (0.04f * k * sc);
            V3 tip = root + (s * (float)k * std::cos(flapA) + u * std::sin(flapA)) * span;
            D.tri(root + f * 0.06f * sc, root - f * 0.08f * sc, tip - f * 0.04f * sc, wing, M_PLAIN);
        }
        if (!fly) for (int k = -1; k <= 1; k += 2) D.limb(c + s * 0.03f * k, b.pos + s * 0.03f * k, 0.008f, 0.008f, hexc(0xd35400), M_PLAIN, 3);
    }
}
static void drawLetters(Mesh& D) {
    for (auto& L : g_letters) {
        if (L.got) continue;
        float a = g_time * 1.8f; V3 f(std::cos(a), 0, std::sin(a)), s = cross(f, V3(0, 1, 0));
        V3 c = L.p + V3(0, std::sin(g_time * 2.5f) * 0.12f, 0);
        unsigned char ch = (unsigned char)L.c; float px = 0.13f;
        for (int r = 0; r < 7; r++) for (int q = 0; q < 5; q++) if (g_font[ch][r] & (1 << (4 - q))) {
            V3 p = c + s * ((q - 2) * px) + V3(0, (3 - r) * px, 0);
            D.box(m4basis(s, V3(0, 1, 0), f, p), V3(px * 0.48f, px * 0.48f, px * 0.5f), hexc(0xffd23f), M_EMIT);
        }
        for (int k = 0; k < 3; k++) if (g_rng.chance(0.05f)) emit(c + V3(g_rng.r(-0.4f, 0.4f), g_rng.r(-0.5f, 0.5f), g_rng.r(-0.4f, 0.4f)), V3(0, 0.4f, 0), 0.8f, 0.04f, rgb(1, 0.9f, 0.4f), PM_ADD);
    }
}
static void drawBoats(Mesh& D) {
    for (auto& b : g_boats) {
        V3 f(std::cos(b.yaw), 0, std::sin(b.yaw)), s = cross(f, V3(0, 1, 0));
        float roll = std::sin(b.bob * 0.9f + b.p.x * 0.01f) * 0.04f, pitch = std::sin(b.bob * 0.7f) * 0.025f;
        Q q = qmul(qaxis(f, roll), qaxis(s, pitch));
        M4 m = m4basis(qrot(q, f), qrot(q, V3(0, 1, 0)), qrot(q, s), b.p + V3(0, std::sin(b.bob * 1.1f) * 0.2f, 0));
        D.append(b.type == 0 ? g_meshFerry : g_meshSail, m);
    }
}

// ---------------------------------------------------------------------------
//  SKATER: physics, tricks, grinds, manuals, combos, bails
// ---------------------------------------------------------------------------
static const float GRAV = 12.0f;
enum SkState { ST_GROUND = 0, ST_AIR, ST_GRIND, ST_BAIL };
enum FlipType { FL_KICK = 0, FL_HEEL, FL_SHUV, FL_TRE, FL_IMPOSSIBLE };
static const char* FLIP_NAMES[5] = {"KICKFLIP", "HEELFLIP", "POP SHOVE-IT", "360 FLIP", "IMPOSSIBLE"};
static const char* FLIP_DOUBLE[5] = {"DOUBLE KICKFLIP", "DOUBLE HEELFLIP", "360 SHOVE-IT", "DOUBLE 360 FLIP", "DOUBLE IMPOSSIBLE"};
static const int FLIP_PTS[5] = {300, 300, 250, 600, 650};
static const char* GRAB_NAMES[5] = {"INDY", "MELON", "STALEFISH", "NOSEGRAB", "TAILGRAB"};
static const char* GRIND_NAMES[6] = {"50-50 GRIND", "5-0 GRIND", "NOSEGRIND", "BOARDSLIDE", "CROOKED GRIND", "SMITH GRIND"};
static const int GRIND_PTS[6] = {150, 200, 200, 250, 300, 300};
enum GrindType { GR_5050 = 0, GR_50, GR_NOSE, GR_BOARD, GR_CROOK, GR_SMITH };

struct Input {
    bool l = false, r = false, u = false, d = false, space = false, flip = false, grab = false, grind = false, slide = false;
    bool spaceP = false, spaceR = false, flipP = false, grabP = false, grindP = false, manualP = false, noseP = false;
};

struct ComboEntry { std::string name; float pts; };
struct Combo {
    std::vector<ComboEntry> list; bool active = false; float graceT = 0;
    float base() const { float s = 0; for (auto& e : list) s += e.pts; return s; }
    int mult() const { return std::max(1, std::min(25, (int)list.size())); }
    void clear() { list.clear(); active = false; graceT = 0; }
    int add(const std::string& n, float pts) {
        int rep = 0; for (auto& e : list) if (e.name == n) rep++;
        list.push_back({n, pts * std::pow(0.5f, (float)std::min(rep, 4))}); active = true;
        return (int)list.size() - 1;
    }
};
static Combo g_combo;
static long long g_score = 0, g_best = 0; static int g_bestCombo = 0;
struct Popup { std::string text; float t; V4 col; int big; };
static std::vector<Popup> g_popups;
static bool g_logPopups = false;
static void popup(const std::string& s, V4 c, int big = 0) { if (g_logPopups) fprintf(stderr, "    popup: %s\n", s.c_str()); g_popups.push_back({s, big ? 2.6f : 1.8f, c, big}); if (g_popups.size() > 6) g_popups.erase(g_popups.begin()); }

// game mode
static int g_mode = 0;          // 0 free skate, 1 two-minute session
static float g_sessionT = 0; static bool g_sessionOver = false; static float g_sessionOverT = 0; static long long g_bestSession = 0;
static int g_lettersGot = 0;

// replay trick marker
struct TrickMark { long long startF = -1, endF = -1, apexF = -1; std::string label; int pts = 0; bool bail = false; };
static TrickMark g_lastTrick; static long long g_frame = 0;

// ------- Ragdoll (verlet) -------
enum { RJ_HEAD = 0, RJ_NECK, RJ_CHEST, RJ_PELVIS, RJ_SHL, RJ_ELL, RJ_HAL, RJ_SHR, RJ_ELR, RJ_HAR, RJ_HIPL, RJ_KNL, RJ_ANL, RJ_HIPR, RJ_KNR, RJ_ANR, RJ_N };
struct Ragdoll {
    V3 p[RJ_N], pp[RJ_N]; std::vector<std::array<int, 2>> sticks; std::vector<float> rest;
    void init(const Joints& J, const V3& vel, float dt) {
        V3 src[RJ_N] = {J.head, J.neck, J.chest, J.pelvis, J.sh[0], J.el[0], J.ha[0], J.sh[1], J.el[1], J.ha[1], J.hip[0], J.kn[0], J.an[0], J.hip[1], J.kn[1], J.an[1]};
        V3 spin(g_rng.r(-2, 2), 0, g_rng.r(-2, 2));
        for (int i = 0; i < RJ_N; i++) { p[i] = src[i]; V3 v = vel + cross(spin, src[i] - J.pelvis) + V3(0, 1.2f, 0); pp[i] = p[i] - v * dt; }
        int s[][2] = {{0, 1}, {1, 2}, {2, 3}, {1, 4}, {4, 5}, {5, 6}, {1, 7}, {7, 8}, {8, 9}, {3, 10}, {10, 11}, {11, 12}, {3, 13}, {13, 14}, {14, 15},
                      {4, 7}, {10, 13}, {2, 10}, {2, 13}, {4, 3}, {7, 3}, {0, 2}, {4, 10}, {7, 13}};
        sticks.clear(); rest.clear();
        for (auto& k : s) { sticks.push_back({k[0], k[1]}); rest.push_back(len(p[k[0]] - p[k[1]])); }
    }
    void step(float dt) {
        for (int i = 0; i < RJ_N; i++) {
            V3 v = (p[i] - pp[i]) * 0.995f; pp[i] = p[i]; p[i] += v + V3(0, -GRAV * dt * dt, 0);
        }
        for (int it = 0; it < 6; it++) {
            for (size_t k = 0; k < sticks.size(); k++) {
                V3& a = p[sticks[k][0]]; V3& b = p[sticks[k][1]]; V3 d = b - a; float L = len(d); if (L < 1e-5f) continue;
                V3 c = d * (0.5f * (L - rest[k]) / L); a += c; b -= c;
            }
            for (int i = 0; i < RJ_N; i++) {
                float r = (i == RJ_HEAD) ? 0.12f : 0.06f;
                float gh = (p[i].z < SEAWALL_Z) ? WATER_Y - 0.2f : groundAt(p[i].x, p[i].z, p[i].y + 0.6f).h;
                if (p[i].y < gh + r) { p[i].y = gh + r; pp[i].x = lerpf(pp[i].x, p[i].x, 0.25f); pp[i].z = lerpf(pp[i].z, p[i].z, 0.25f); if (pp[i].y < p[i].y) pp[i].y = lerpf(pp[i].y, p[i].y, 0.6f); }
            }
        }
    }
    void toJoints(Joints& J) const {
        J.head = p[RJ_HEAD]; J.neck = p[RJ_NECK]; J.chest = p[RJ_CHEST]; J.pelvis = p[RJ_PELVIS];
        J.sh[0] = p[RJ_SHL]; J.el[0] = p[RJ_ELL]; J.ha[0] = p[RJ_HAL]; J.sh[1] = p[RJ_SHR]; J.el[1] = p[RJ_ELR]; J.ha[1] = p[RJ_HAR];
        J.hip[0] = p[RJ_HIPL]; J.kn[0] = p[RJ_KNL]; J.an[0] = p[RJ_ANL]; J.hip[1] = p[RJ_HIPR]; J.kn[1] = p[RJ_KNR]; J.an[1] = p[RJ_ANR];
        J.up = norm(J.neck - J.pelvis);
        V3 sa = J.sh[1] - J.sh[0]; J.fwd = norm(cross(J.up, sa)); if (len2(J.fwd) < 0.1f) J.fwd = V3(1, 0, 0);
        for (int i = 0; i < 2; i++) { V3 sh = norm(J.an[i] - J.kn[i]); V3 t = norm(cross(sh, cross(J.fwd, sh))); J.toe[i] = J.an[i] + t * 0.15f; }
    }
};

// ------- Render pose (also what the replay records) -------
struct SkPose {
    V3 pos; V3 L = V3(1, 0, 0), U = V3(0, 1, 0);  // body base frame at board contact
    Q boardQ; V3 boardPos;                         // final board transform (incl. tricks)
    Q baseQ; V3 basePos;                           // board transform without flip (feet attach here)
    float crouch = 0.2f, lean = 0, pushPh = -1, brake = 0, slide = 0, slideDir = 1, manualAmt = 0, grabBlend = 0, flipLift = 0, armsUp = 0, squash = 0, balance = 0, twist = 0;
    int grabType = 0, state = 0, grindType = -1, railKind = -1; float wheelRot = 0, speed = 0; V3 vel;
    bool bail = false; V3 rag[RJ_N]; Q bailBoardQ; V3 bailBoardPos;
    bool popEvt = false, landEvt = false, sparks = false;
};

struct Skater {
    V3 pos, vel; float heading = -PI / 2, speed = 0; int st = ST_GROUND;
    Surf surf; float slopeAlong = 0;
    float crouch = 0.2f, charge = 0; bool charging = false; float pushT = -1, pushCool = 0; bool sliding = false; float slideAmt = 0, slideDir = 1, brake = 0;
    bool manual = false; int manualType = 1; float bal = 0, balV = 0, balNoise = 0, manualT = 0; int manualIdx = -1;
    float squash = 0, lean = 0;
    float airT = 0, spin = 0, spinVel = 0; bool vertAir = false; float autoSpinLeft = 0, autoDir = 1; bool popped = false; V3 takeoff; float maxY = 0; long long apexF = -1;
    int flip = -1; float flipT = 0, flipDur = 0.42f; bool flipDouble = false; int flipsDone = 0; int trickCountAir = 0;
    int grab = -1; float grabT = 0, grabBlend = 0; int grabIdx = -1;
    float manualBuffer = 0; int manualBufType = 1; float grindBuffer = 0; int grindBufType = 0;
    int rail = -1, seg = 0; float segT = 0, gSpeed = 0; int gType = 0; float gTime = 0, gDist = 0; int gIdx = -1; int gStartSeg = 0; bool gKink = false; float grindCool = 0; int lastRail = -1;
    float bailT = 0; Ragdoll rag; V3 bbPos, bbVel; Q bbQ; V3 bbW; std::string bailReason;
    int onDyn = -1; float wheelRot = 0;
    int hopCar = -1; bool hopScored = false; bool trackCrossArm = false; float trackPrev = 0; int trackType = -1;
    V3 lastSafe; float safeT = 0;
    float boostCool = 0; bool hillBombDone = false; float idleT = 0;
    SkPose pose;
    V3 fwd() const { return V3(std::cos(heading), 0, std::sin(heading)); }
};
static Skater S;

static int dirKeyType(const Input& in, int neutral) {
    if (in.u && (in.l || in.r)) return 6;
    if (in.u) return 1; if (in.d) return 2; if (in.l) return 3; if (in.r) return 4;
    return neutral;
}

static void bankCombo();
static void skaterBail(const char* why);

static void comboTouch() { g_combo.graceT = 0; }
static void awardGap(const char* name, int pts) {
    g_combo.add(name, (float)pts); popup(std::string(name) + "  +" + std::to_string(pts), hexc(0x7CFFB2), 1); sfx(SFX_DING, 0.9f, 1.f);
    if (S.st == ST_GROUND && !S.manual) g_combo.graceT = 0.3f;
}
static void awardTrickBonus(const char* name, int pts) {
    g_combo.add(name, (float)pts); popup(std::string(name) + "  +" + std::to_string(pts), hexc(0x9fd8ff), 0);
    if (S.st == ST_GROUND && !S.manual) g_combo.graceT = 0.3f;
}
static void markTrickWindow(bool bail) {
    g_lastTrick.endF = g_frame; g_lastTrick.bail = bail;
    if (g_lastTrick.startF < 0 || g_lastTrick.startF > g_frame) g_lastTrick.startF = g_frame - 240;
    if (g_lastTrick.apexF < g_lastTrick.startF) g_lastTrick.apexF = (g_lastTrick.startF + g_lastTrick.endF) / 2;
}
static void bankCombo() {
    if (g_combo.list.empty()) { g_combo.clear(); return; }
    long long total = (long long)(g_combo.base() * g_combo.mult());
    g_score += total; if (g_score > g_best && g_mode == 0) g_best = g_score;
    if (total > g_bestCombo) g_bestCombo = (int)total;
    std::string label;
    for (size_t i = 0; i < g_combo.list.size() && i < 6; i++) { if (i) label += " + "; label += g_combo.list[i].name; }
    if (g_combo.list.size() > 6) label += " + ...";
    g_lastTrick.label = label; g_lastTrick.pts = (int)total;
    markTrickWindow(false);
    popup("+" + std::to_string(total), total > 5000 ? hexc(0xffd23f) : hexc(0xffffff), total > 1500 ? 2 : 0);
    sfx(SFX_COMBO, std::min(1.f, 0.4f + total / 8000.f), 1.f);
    g_lastComboPts = (int)total;
    if (total >= 1500) pedsCheer((int)total);
    g_combo.clear();
}

static void resetSkaterAt(const V3& p, float heading) {
    S.pos = p; S.pos.y = groundAt(p.x, p.z, p.y + 1.f).h; S.heading = heading; S.speed = 0; S.vel = V3(); S.st = ST_GROUND; S.manual = false; S.sliding = false;
    S.flip = -1; S.grab = -1; S.grabBlend = 0; S.charging = false; S.charge = 0; S.pushT = -1; S.lastSafe = S.pos; S.onDyn = -1; S.rail = -1;
    g_combo.clear();
}

static void startAir(bool popped) {
    S.st = ST_AIR; S.airT = 0; S.spin = 0; S.spinVel = 0; S.flip = -1; S.flipsDone = 0; S.trickCountAir = 0; S.grab = -1; S.grabIdx = -1;
    S.takeoff = S.pos; S.maxY = S.pos.y; S.popped = popped; S.hopCar = -1; S.hopScored = false; S.autoSpinLeft = 0;
    S.vertAir = false;
    if (S.surf.kind == SURF_QP && S.slopeAlong > 1.2f && S.vel.y > 2.f) {
        const QPipe& q = g_qps[S.surf.id]; V3 into = qpInto(q);
        float c = dot(S.vel, into); S.vel -= into * c; S.vel -= into * 0.35f;
        S.vertAir = true; float tAir = 2.f * S.vel.y / GRAV; S.autoSpinLeft = PI; S.autoDir = (S.lean >= 0) ? 1.f : -1.f;
        (void)tAir;
    }
    if (g_lastTrick.startF < 0 || !g_combo.active) g_lastTrick.startF = g_frame - 70;
    g_lastTrick.apexF = g_frame;
    S.trackPrev = 0; S.trackType = -1;
    if (S.pos.z > 28 && std::fabs(S.pos.x) < 7) { S.trackType = 0; S.trackPrev = S.pos.x; }
    else if (S.pos.z > 8 && S.pos.z < 24) { S.trackType = 1; S.trackPrev = S.pos.z - 16.f; }
    S.onDyn = -1;
}
static void doOllie(float charge) {
    V3 f = S.fwd(); float sa = S.slopeAlong; float cT = 1.f / std::sqrt(1 + sa * sa), sT = sa * cT;
    float pop = 4.6f + 2.7f * charge;
    S.vel = (f * cT + V3(0, sT, 0)) * S.speed + V3(0, pop, 0);
    if (S.surf.kind == SURF_DYN && S.surf.id >= 0 && S.surf.id < (int)g_dyn.size()) S.vel += g_dyn[S.surf.id].vel;
    if (S.manual) { S.manual = false; }
    S.charging = false; S.charge = 0; S.pushT = -1; S.sliding = false;
    startAir(true);
    S.pos.y += 0.02f;
    sfx(SFX_POP, 0.9f + charge * 0.2f, 1.f + charge * 0.1f);
    g_sk.popEvent = true;
    comboTouch();
}
static void startFlip(int type) {
    S.flip = type; S.flipT = 0; S.flipDouble = false; S.flipDur = (type == FL_TRE || type == FL_IMPOSSIBLE) ? 0.5f : 0.42f;
    sfx(SFX_FLIP, 0.7f, 1.f + 0.1f * type);
}
static void completeFlip() {
    g_combo.add(S.flipDouble ? FLIP_DOUBLE[S.flip] : FLIP_NAMES[S.flip], FLIP_PTS[S.flip] * (S.flipDouble ? 1.9f : 1.f));
    S.flip = -1; S.flipsDone++; S.trickCountAir++;
}
static void finishGrab() {
    if (S.grab >= 0) {
        if (S.grabIdx >= 0 && S.grabIdx < (int)g_combo.list.size()) g_combo.list[S.grabIdx].pts = 200 + 450 * S.grabT;
        S.grab = -1; S.grabIdx = -1;
    }
}
static void tallySpin() {
    float deg = std::fabs(S.spin) * 180.f / PI; int halves = (int)((deg + 45.f) / 180.f);
    if (halves > 0) { std::string n = std::string(S.spin > 0 ? "FS " : "BS ") + std::to_string(halves * 180); g_combo.add(n, 220.f * halves); S.trickCountAir++; }
    S.spin = 0;
}

static void startManual(int type) {
    S.manual = true; S.manualType = type; S.bal = g_rng.r(-0.15f, 0.15f); S.balV = 0; S.manualT = 0;
    S.manualIdx = g_combo.add(type > 0 ? "MANUAL" : "NOSE MANUAL", 100); comboTouch();
}
static void endManual(bool bank) {
    if (!S.manual) return;
    S.manual = false; S.manualIdx = -1;
    if (bank) g_combo.graceT = 0.2f;
}

static void startGrind(const RailHit& h) {
    const Rail& R = g_rails[h.rail];
    V3 a = R.p[h.seg], b = R.p[h.seg + 1], d = norm(b - a);
    float along = dot(S.vel, d);
    float spd = std::max(std::fabs(along), std::max(0.55f * hlen(S.vel), 2.2f));
    S.gSpeed = (along >= 0 ? 1.f : -1.f) * spd;
    S.rail = h.rail; S.seg = h.seg; S.segT = h.t; S.gTime = 0; S.gDist = 0; S.gStartSeg = h.seg; S.gKink = false;
    int bt = S.grindBufType;
    S.gType = (bt == 1) ? GR_NOSE : (bt == 2) ? GR_50 : (bt == 3) ? GR_BOARD : (bt == 4) ? GR_SMITH : (bt == 6) ? GR_CROOK : GR_5050;
    if (S.flip >= 0) completeFlip();
    finishGrab(); tallySpin();
    S.pos = h.p; S.st = ST_GRIND; S.bal = g_rng.r(-0.1f, 0.1f); S.balV = 0; S.grindBuffer = 0;
    std::string nm = GRIND_NAMES[S.gType];
    S.gIdx = g_combo.add(nm, (float)GRIND_PTS[S.gType]);
    sfx(SFX_GRINDSTART, 1.f, R.kind == RK_LEDGE || R.kind == RK_BENCH ? 0.7f : 1.f);
    V3 dh = flat(d) * (S.gSpeed >= 0 ? 1.f : -1.f); if (len2(dh) > 1e-4f) S.heading = std::atan2(dh.z, dh.x);
    comboTouch();
}
static void endGrindChecks() {
    if (S.rail < 0) return;
    const Rail& R = g_rails[S.rail];
    if (R.name == "BAYSIDE RAIL" && S.gDist > 10.f) awardGap("BAYSIDE RAIL", 400 + (int)(S.gDist * 20));
    if (R.name == "HUBBA" && S.gDist > 6.5f) awardGap("HUBBA GAP", 900);
    if (R.name == "KINK RAIL" && S.gKink) awardGap("KINK RAIL", 800);
    if (R.name == "RAMP LEDGE" && S.gDist > 16.f) awardGap("RAMP LEDGE LIPSLIDE", 600);
    if (R.name == "STAIR RAIL" && S.gDist > 6.f) awardGap("STAIR RAIL", 600);
    S.lastRail = S.rail; S.grindCool = 0.35f; S.rail = -1;
}
static void leaveGrind(const V3& vel, bool popped) {
    endGrindChecks();
    S.vel = vel; startAir(popped);
}

static void skaterBail(const char* why) {
    if (S.st == ST_BAIL) return;
    // capture current pose as joints to seed the ragdoll
    extern void poseToJoints(const SkPose& P, Joints& J);
    Joints J; poseToJoints(S.pose, J);
    V3 v = (S.st == ST_GROUND) ? S.fwd() * S.speed : S.vel;
    if (S.st == ST_GRIND) v = S.fwd() * std::fabs(S.gSpeed);
    S.rag.init(J, v * 0.85f, 1.f / 120.f);
    S.bbPos = S.pose.boardPos; S.bbVel = v * 0.9f + V3(g_rng.r(-1.5f, 1.5f), g_rng.r(1.5f, 3.f), g_rng.r(-1.5f, 1.5f)); S.bbQ = S.pose.boardQ; S.bbW = V3(g_rng.r(-12, 12), g_rng.r(-8, 8), g_rng.r(-12, 12));
    if (S.rail >= 0) endGrindChecks();
    if (g_logPopups) fprintf(stderr, "    BAIL REASON: %s at %.1f %.1f %.1f\n", why, S.pos.x, S.pos.y, S.pos.z);
    S.st = ST_BAIL; S.bailT = 0; S.bailReason = why; S.manual = false; S.sliding = false; S.flip = -1; S.grab = -1; S.grabBlend = 0;
    if (!g_combo.list.empty()) popup("BAIL!  COMBO LOST", hexc(0xff5a5a), 1); else popup("BAIL!", hexc(0xff5a5a), 1);
    g_lastTrick.label = std::string("BAIL - ") + why; g_lastTrick.pts = 0; markTrickWindow(true);
    g_combo.clear();
    sfx(SFX_BAIL, 1.f, 1.f);
    for (auto& p : g_peds) if (hlen(p.pos - S.pos) < 15 && p.state == PS_WALK && g_rng.chance(0.5f)) { bubbleSay(p, g_rng.chance(0.5f) ? "OOF!" : "YOU OK?!", 2.f); }
}
static void skaterKnock(const char* why, const V3& push) { if (S.st == ST_BAIL) return; S.vel += push; skaterBail(why); }
static void hydroBoost(const V3& at) {
    if (S.st == ST_BAIL || S.boostCool > 0) return;
    if (S.st == ST_GRIND) leaveGrind(S.fwd() * std::fabs(S.gSpeed), false);
    if (S.st == ST_GROUND) { S.vel = S.fwd() * S.speed; S.manual = false; startAir(true); }
    S.vel.y = std::max(S.vel.y, 12.5f); S.vel.x += (S.pos.x - at.x) * 0.5f; S.vel.z += (S.pos.z - at.z) * 0.5f;
    S.boostCool = 1.2f;
    awardTrickBonus("HYDRO BOOST", 350); sfx(SFX_SPLASH, 1.f, 1.2f);
}

static void land(const Surf& s, float impact);

static void updateGround(float dt, const Input& in) {
    if (S.onDyn >= 0 && S.onDyn < (int)g_dyn.size()) { const DynBox& b = g_dyn[S.onDyn]; S.pos += b.vel * dt; S.heading += b.yawRate * dt; }
    Surf s = groundAt(S.pos.x, S.pos.z, S.pos.y + 0.35f);
    V3 f = S.fwd();
    float sa = s.gx * f.x + s.gz * f.z; S.slopeAlong = sa; S.surf = s;
    float cT = 1.f / std::sqrt(1 + sa * sa), sT = sa * cT;
    float steer = (in.r ? 1.f : 0.f) - (in.l ? 1.f : 0.f);
    float aspd = std::fabs(S.speed);
    float turnRate = lerpf(2.7f, 1.45f, clampf(aspd / 16.f, 0, 1)) * (S.sliding ? 0.35f : 1.f);
    S.heading += steer * turnRate * dt;
    S.lean = approach(S.lean, steer * clampf(aspd / 5.f, 0.2f, 1.f), 7.f, dt);
    // ollie charge / pop
    if (in.space && !S.charging) { S.charging = true; S.charge = 0; }
    if (S.charging) S.charge = std::min(1.f, S.charge + dt / 0.55f);
    if (S.charging && !in.space) { doOllie(S.charge); return; }
    if (in.flipP) { doOllie(std::max(S.charge, 0.35f)); startFlip(dirKeyType(in, 0) == 0 ? FL_KICK : (dirKeyType(in, 0) == 3 ? FL_HEEL : dirKeyType(in, 0) == 4 ? FL_SHUV : dirKeyType(in, 0) == 1 || dirKeyType(in, 0) == 6 ? FL_TRE : FL_IMPOSSIBLE)); return; }
    if (in.grindP) { S.grindBuffer = 0.4f; S.grindBufType = dirKeyType(in, 0); doOllie(std::max(S.charge, 0.22f)); S.grindBuffer = 0.4f; return; }
    // manuals
    if (in.manualP || in.noseP) {
        int t = in.noseP ? -1 : 1;
        if (!S.manual) startManual(t); else if (S.manualType != t) { S.manualType = t; S.manualIdx = g_combo.add(t > 0 ? "MANUAL" : "NOSE MANUAL", 100); } else endManual(true);
    }
    float targetCrouch = S.charging ? 0.35f + 0.6f * S.charge : (S.manual ? 0.25f : 0.12f + std::min(0.2f, aspd * 0.012f));
    if (S.brake > 0.1f) targetCrouch = 0.35f;
    S.crouch = approach(S.crouch, targetCrouch, 10.f, dt);
    // pushing
    S.pushCool -= dt;
    if (in.u && !S.manual && !S.sliding && !S.charging && S.speed < 9.5f && S.pushT < 0 && S.pushCool <= 0 && std::fabs(sa) < 0.3f) S.pushT = 0;
    if (S.pushT >= 0) {
        S.pushT += dt; float ph = S.pushT / 0.6f;
        if (ph > 0.22f && ph < 0.62f) S.speed += (S.speed > -0.5f ? 1.f : 0.f) * 7.5f * dt * (1.f - clampf(S.speed / 10.f, 0, 1) * 0.5f);
        if (ph >= 1.f) { S.pushT = -1; S.pushCool = 0.04f; }
    }
    // brake (foot drag)
    S.brake = approach(S.brake, (in.d && !S.manual && !S.sliding) ? 1.f : 0.f, 10.f, dt);
    if (in.d && !S.manual && !S.sliding) { float b = std::min(std::fabs(S.speed), 4.5f * dt); S.speed -= signf(S.speed) * b; if (aspd > 2 && g_rng.chance(0.3f)) emit(S.pos - f * 0.5f + V3(0, 0.03f, 0), V3(g_rng.r(-0.3f, 0.3f), 0.3f, g_rng.r(-0.3f, 0.3f)), 0.6f, 0.08f, rgb(0.75f, 0.72f, 0.66f, 0.5f), PM_SOFT, 0, 1.f, 0.3f); }
    // powerslide
    if (in.slide && aspd > 3.5f && !S.manual && !S.sliding) { S.sliding = true; S.slideDir = steer != 0 ? steer : 1.f; }
    if (S.sliding) {
        S.slideAmt = approach(S.slideAmt, 1.f, 12.f, dt);
        S.speed -= signf(S.speed) * std::min(std::fabs(S.speed), 9.5f * dt);
        if (g_rng.chance(0.8f)) emit(S.pos + V3(g_rng.r(-0.3f, 0.3f), 0.04f, g_rng.r(-0.3f, 0.3f)), V3(g_rng.r(-0.6f, 0.6f), g_rng.r(0.2f, 0.8f), g_rng.r(-0.6f, 0.6f)) + f * (S.speed * 0.2f), g_rng.r(0.8f, 1.4f), 0.12f, rgb(0.82f, 0.8f, 0.76f, 0.45f), PM_SOFT, 0, 1.2f, 0.5f);
        if (!in.slide || std::fabs(S.speed) < 1.2f) S.sliding = false;
    } else S.slideAmt = approach(S.slideAmt, 0.f, 8.f, dt);
    // slope gravity, rolling friction, air drag
    S.speed -= GRAV * sT * dt;
    float fr = 0.2f + (S.manual ? 0.12f : 0.f) + (s.kind == SURF_TERRAIN && s.h > 0.1f && S.pos.z < 8 && S.pos.z > -50 ? 0.08f : 0.f);
    S.speed -= signf(S.speed) * std::min(std::fabs(S.speed), fr * dt);
    float drag = S.charging ? 0.0034f : 0.0052f;
    S.speed -= signf(S.speed) * drag * S.speed * S.speed * dt;
    // manual balance
    if (S.manual) {
        S.manualT += dt;
        float input = (in.u ? 1.f : 0.f) - (in.d ? 1.f : 0.f);
        S.balNoise += (g_rng.f() - 0.5f) * dt * 8.f; S.balNoise *= (1 - dt * 0.8f);
        S.balV += ((1.6f + S.manualT * 0.12f) * S.bal + S.balNoise * (1.0f + S.manualT * 0.1f) - input * 3.6f * (float)S.manualType) * dt;
        S.balV *= (1 - dt * 1.2f); S.bal += S.balV * dt;
        if (S.manualIdx >= 0 && S.manualIdx < (int)g_combo.list.size()) g_combo.list[S.manualIdx].pts = 100 + 130 * S.manualT;
        if (std::fabs(S.bal) >= 1.f) { skaterBail("LOST BALANCE"); return; }
        if (std::fabs(S.speed) < 0.6f) endManual(true);
    }
    // move
    float dist = S.speed * cT * dt;
    V3 np = S.pos + f * dist;
    int what = 0;
    if (std::fabs(dist) > 1e-5f && blockedAt(np.x, np.z, S.pos.y, 0.34f, &what)) {
        if (what >= 100 && what < 1000 + 100) {
            int vi = what - 100;
            if (vi < (int)g_dyn.size()) {
                V3 rel = f * S.speed - g_dyn[vi].vel;
                if (len(rel) > 3.f && g_dyn[vi].owner < 1000) { skaterKnock(g_veh[g_dyn[vi].owner].type == VT_ROBOTAXI ? "ROBOTAXI FENDER-BENDER" : "HIT BY A CABLE CAR", g_dyn[vi].vel * 0.5f); return; }
            }
        }
        bool bx = blockedAt(S.pos.x + f.x * dist, S.pos.z, S.pos.y, 0.34f), bz = blockedAt(S.pos.x, S.pos.z + f.z * dist, S.pos.y, 0.34f);
        float headOn = 1.f;
        if (!bx && std::fabs(f.x) > 0.25f) { np = V3(S.pos.x + f.x * dist, S.pos.y, S.pos.z); headOn = std::fabs(f.z); float tx = f.x > 0 ? 0.f : PI; S.heading += wrapAngle(tx - S.heading) * 0.15f; S.speed *= (1 - headOn * 0.4f); }
        else if (!bz && std::fabs(f.z) > 0.25f) { np = V3(S.pos.x, S.pos.y, S.pos.z + f.z * dist); headOn = std::fabs(f.x); float tz = f.z > 0 ? PI / 2 : -PI / 2; S.heading += wrapAngle(tz - S.heading) * 0.15f; S.speed *= (1 - headOn * 0.4f); }
        else { np = S.pos; headOn = 1.f; }
        if (headOn > 0.7f && aspd > 8.5f) { skaterBail("SLAMMED INTO A WALL"); return; }
        if (np.x == S.pos.x && np.z == S.pos.z) { S.speed = -S.speed * 0.25f; sfx(SFX_LAND, 0.4f, 0.7f); }
    }
    // quarter pipe: reaching the coping while riding up launches you straight up (vert air)
    if (s.kind == SURF_QP && s.id >= 0 && S.speed > 1.0f) {
        const QPipe& q = g_qps[s.id]; V3 into = qpInto(q);
        float dc = 0, dn = 0; bool inNow = qpLocal(q, S.pos.x, S.pos.z, dc), inNext = qpLocal(q, np.x, np.z, dn);
        if (dot(f, into) > 0.3f && inNow && dc < q.dlen && (!inNext || dn >= q.dlen - 0.005f) && sa > 1.0f) {
            float ang = 80.f * PI / 180.f;
            S.vel = (into * std::cos(ang) + V3(0, std::sin(ang), 0)) * S.speed + flat(f - into * dot(f, into)) * S.speed * 0.3f;
            S.pos.y = qpProfile(q, dc, nullptr) + 0.01f; S.slopeAlong = std::max(sa, 1.5f); S.surf = s;
            if (S.manual) S.manual = false;
            startAir(false);
            return;
        }
    }
    Surf ns = groundAt(np.x, np.z, S.pos.y + 0.34f);
    float predicted = S.pos.y + sa * dist;
    float deficit = predicted - ns.h;
    if (deficit > 0.5f * GRAV * dt * dt + 0.004f && aspd > 0.5f) {
        S.vel = (f * cT + V3(0, sT, 0)) * S.speed;
        if (S.onDyn >= 0 && S.onDyn < (int)g_dyn.size()) S.vel += g_dyn[S.onDyn].vel;
        S.pos = np; S.pos.y = predicted;
        if (S.manual) { /* keep manual entry, continue combo in air */ S.manual = false; }
        startAir(false);
        return;
    }
    S.pos = np; S.pos.y = ns.h; S.surf = ns;
    S.onDyn = (ns.kind == SURF_DYN) ? ns.id : -1;
    S.vel = (f * cT + V3(0, sT, 0)) * S.speed;
    if (S.speed < -0.8f && std::fabs(sa) < 0.06f && !S.manual) { S.heading += PI; S.speed = -S.speed; }
    S.wheelRot += S.speed * dt / 0.027f;
    // bank combo after grace
    if (g_combo.active && !S.manual) { g_combo.graceT -= dt; if (g_combo.graceT <= 0 && S.st == ST_GROUND) bankCombo(); }
    if (S.onDyn >= 0 && S.onDyn < (int)g_dyn.size() && g_combo.active) { /* riding a robotaxi roof */ if (!g_combo.list.empty()) g_combo.list.back().pts += 150 * dt; g_combo.graceT = 0.3f; }
    // hill bomb
    if (S.pos.z > 30 && aspd > 16.5f && !S.hillBombDone) { S.hillBombDone = true; awardGap("HILL BOMB", 500); }
    if (S.pos.z > 240) S.hillBombDone = false;
    // safe point
    S.safeT -= dt; if (S.safeT < 0 && s.kind != SURF_DYN && S.pos.z > SEAWALL_Z + 1) { S.safeT = 0.5f; S.lastSafe = S.pos; }
}

static void land(const Surf& s, float impact) {
    V3 f = S.fwd();
    V3 vh = flat(S.vel); float vhl = len(vh);
    bool fakie = false;
    if (vhl > 1.5f && !S.vertAir) {
        float tr = std::atan2(vh.z, vh.x), d = wrapAngle(S.heading - tr);
        if (std::fabs(d) < 0.85f) {}
        else if (std::fabs(d) > PI - 0.85f) fakie = true;
        else { skaterBail("LANDED SIDEWAYS"); return; }
    }
    if (S.flip >= 0) { if (S.flipT < S.flipDur * 0.78f) { skaterBail("UNDER-ROTATED FLIP"); return; } completeFlip(); }
    if (S.grabBlend > 0.55f && S.grab >= 0) { skaterBail("STILL GRABBING"); return; }
    if (impact > 15.f) { skaterBail("TOO MUCH HANG TIME"); return; }
    finishGrab();
    float sa = s.gx * f.x + s.gz * f.z; V3 t = norm(f + V3(0, sa, 0));
    S.speed = dot(S.vel, t);
    if (s.kind == SURF_DYN && s.id >= 0 && s.id < (int)g_dyn.size()) S.speed = dot(S.vel - g_dyn[s.id].vel, t);
    bool revert = false;
    if (fakie || S.speed < 0) { if (S.speed < 0) { S.heading += PI; S.speed = -S.speed; } revert = true; }
    S.surf = s; S.slopeAlong = sa;
    bool tiny = !S.popped && S.airT < 0.3f && S.trickCountAir == 0;
    tallySpin();
    if (S.popped && S.trickCountAir == 0 && S.flipsDone == 0) {
        if (S.vertAir) g_combo.add("VERT AIR", 250);
        else if (S.grabIdx < 0) g_combo.add("OLLIE", 100 + (int)(S.airT * 60));
    }
    if (S.vertAir && revert && S.trickCountAir > 0) g_combo.add("REVERT", 100);
    // gap zones
    for (auto& g : g_gaps) {
        auto inA = [&](const V3& p, bool rev) { return rev ? (p.x >= g.bx0 && p.x <= g.bx1 && p.z >= g.bz0 && p.z <= g.bz1) : (p.x >= g.ax0 && p.x <= g.ax1 && p.z >= g.az0 && p.z <= g.az1 && p.y >= g.aymin); };
        auto inB = [&](const V3& p, bool rev) { return rev ? (p.x >= g.ax0 && p.x <= g.ax1 && p.z >= g.az0 && p.z <= g.az1) : (p.x >= g.bx0 && p.x <= g.bx1 && p.z >= g.bz0 && p.z <= g.bz1); };
        if ((inA(S.takeoff, false) && inB(S.pos, false)) || (g.twoWay && inA(S.takeoff, true) && inB(S.pos, true) && S.takeoff.y >= g.aymin - 0.3f)) awardGap(g.name, g.pts);
    }
    if (s.kind == SURF_DYN && s.id >= 0 && g_dyn[s.id].owner < 1000 && g_veh[g_dyn[s.id].owner].type == VT_ROBOTAXI) awardGap("LIDAR SURF", 1000);
    else if (S.hopCar >= 0 && !S.hopScored) awardGap("ROBOTAXI HOP", 800);
    S.st = ST_GROUND; S.onDyn = (s.kind == SURF_DYN) ? s.id : -1;
    S.squash = clampf(impact / 7.f, 0.15f, 1.f);
    if (!tiny) sfx(SFX_LAND, clampf(0.3f + impact / 8.f, 0.3f, 1.f), 1.f);
    g_sk.popEvent = (impact > 5.f);
    if (S.manualBuffer > 0) { startManual(S.manualBufType); S.manualBuffer = 0; }
    else if (g_combo.active) g_combo.graceT = 0.28f;
    S.popped = false; S.vertAir = false;
    if (!tiny) { g_lastTrick.endF = g_frame; }
}

static void updateAir(float dt, const Input& in) {
    S.airT += dt;
    S.vel.y -= GRAV * dt;
    float steer = (in.r ? 1.f : 0.f) - (in.l ? 1.f : 0.f);
    S.spinVel = approach(S.spinVel, steer * 7.2f, 14.f, dt);
    S.heading += S.spinVel * dt; S.spin += S.spinVel * dt;
    if (S.vertAir && S.autoSpinLeft > 0) {
        float rate = PI / 0.75f; float d = std::min(S.autoSpinLeft, rate * dt);
        S.heading += d * S.autoDir; S.autoSpinLeft -= d;
    }
    S.crouch = approach(S.crouch, 0.55f + S.grabBlend * 0.3f, 8.f, dt);
    S.lean = approach(S.lean, 0.f, 4.f, dt);
    // flips
    if (in.flipP) {
        int dk = dirKeyType(in, 0);
        int type = dk == 0 ? FL_KICK : dk == 3 ? FL_HEEL : dk == 4 ? FL_SHUV : (dk == 1 || dk == 6) ? FL_TRE : FL_IMPOSSIBLE;
        if (S.flip < 0 && S.grab < 0) startFlip(type);
        else if (S.flip >= 0 && !S.flipDouble && S.flipT < S.flipDur * 0.7f) { S.flipDouble = true; S.flipDur *= 1.6f; sfx(SFX_FLIP, 0.7f, 1.3f); }
    }
    if (S.flip >= 0) { S.flipT += dt; if (S.flipT >= S.flipDur) completeFlip(); }
    // grabs
    if (in.grabP && S.grab < 0 && S.flip < 0) {
        int dk = dirKeyType(in, 0);
        S.grab = dk == 0 ? 0 : dk == 3 ? 1 : dk == 4 ? 2 : (dk == 1 || dk == 6) ? 3 : 4; S.grabT = 0;
        S.grabIdx = g_combo.add(GRAB_NAMES[S.grab], 200); S.trickCountAir++;
    }
    if (S.grab >= 0) {
        if (in.grab) { S.grabT += dt; if (S.grabIdx >= 0 && S.grabIdx < (int)g_combo.list.size()) g_combo.list[S.grabIdx].pts = 200 + 450 * S.grabT; }
        else finishGrab();
    }
    S.grabBlend = approach(S.grabBlend, S.grab >= 0 ? 1.f : 0.f, S.grab >= 0 ? 14.f : 10.f, dt);
    // buffers
    if (in.manualP || in.noseP) { S.manualBuffer = 0.45f; S.manualBufType = in.noseP ? -1 : 1; }
    S.manualBuffer -= dt;
    if (in.grindP) { S.grindBuffer = 0.35f; S.grindBufType = dirKeyType(in, 0); }
    if (in.grind && S.grindBuffer < 0.05f) { S.grindBuffer = 0.05f; S.grindBufType = dirKeyType(in, 0); }
    S.grindBuffer -= dt; S.grindCool -= dt;
    if (S.grindBuffer > 0 && S.vel.y < 3.0f) {
        RailHit h = findRail(S.pos, 0.75f, 0.35f, 0.75f);
        if (h.rail >= 0 && !(h.rail == S.lastRail && S.grindCool > 0)) { startGrind(h); return; }
    }
    // integrate
    V3 np = S.pos + S.vel * dt;
    if (blockedAt(np.x, np.z, std::max(S.pos.y, np.y), 0.05f)) {
        bool bx = blockedAt(np.x, S.pos.z, std::max(S.pos.y, np.y), 0.05f), bz = blockedAt(S.pos.x, np.z, std::max(S.pos.y, np.y), 0.05f);
        if (bx) { S.vel.x *= -0.2f; np.x = S.pos.x; }
        if (bz) { S.vel.z *= -0.2f; np.z = S.pos.z; }
        if (!bx && !bz) { S.vel.x *= -0.2f; S.vel.z *= -0.2f; np.x = S.pos.x; np.z = S.pos.z; }
    }
    Surf s = groundAt(np.x, np.z, std::max(S.pos.y, np.y) + 0.05f);
    // special air gaps
    for (size_t i = 0; i < g_dyn.size(); i++) {
        const DynBox& b = g_dyn[i]; if (b.owner >= 1000 || g_veh[b.owner].type != VT_ROBOTAXI) continue;
        if (dynLocal(b, np.x, np.z, 0.2f) && np.y > b.top + 0.02f) S.hopCar = (int)i;
    }
    if (S.trackType == 0 && np.z > 28) {
        float cur = np.x; if (S.trackPrev * cur < 0 && std::fabs(cur) < 2.f) { for (auto& v : g_veh) if (v.type == VT_CABLECAR && len(v.pos - np) < 22.f) { awardGap("CABLE CAR CROSSING", 700); break; } S.trackType = -1; } else S.trackPrev = cur;
    } else if (S.trackType == 1) {
        float cur = np.z - 16.f; if (S.trackPrev * cur < 0) { for (auto& v : g_veh) if (v.type == VT_STREETCAR && len(v.pos - np) < 22.f) { awardGap("STREETCAR CROSSING", 600); break; } S.trackType = -1; } else S.trackPrev = cur;
    }
    if (np.y <= s.h && S.vel.y <= 0) {
        V3 n = norm(V3(-s.gx, 1, -s.gz)); float impact = -dot(S.vel, n);
        if (s.kind == SURF_DYN && s.id >= 0 && s.id < (int)g_dyn.size()) impact = -dot(S.vel - g_dyn[s.id].vel, n);
        S.pos = np; S.pos.y = s.h; land(s, impact); return;
    }
    S.pos = np;
    if (S.pos.y > S.maxY) { S.maxY = S.pos.y; S.apexF = g_frame; g_lastTrick.apexF = g_frame; }
    if (S.pos.z < SEAWALL_Z - 0.2f && S.pos.y < WATER_Y + 0.3f) {
        for (int k = 0; k < 60; k++) emit(S.pos, V3(g_rng.r(-3, 3), g_rng.r(2, 7), g_rng.r(-3, 3)), 1.2f, g_rng.r(0.08f, 0.2f), rgb(0.85f, 0.92f, 1, 0.8f), PM_SOFT, 9.8f, 0.5f);
        sfx(SFX_SPLASH, 1.f, 0.7f); skaterBail("SWIMMING WITH THE SEA LIONS");
    }
    if (S.pos.y < -20) skaterBail("FELL OFF THE MAP");
}

static void updateGrind(float dt, const Input& in) {
    const Rail& R = g_rails[S.rail];
    V3 a = R.p[S.seg], b = R.p[S.seg + 1]; float L = std::max(len(b - a), 0.01f); V3 d = (b - a) / L;
    S.gSpeed += -GRAV * d.y * dt;
    float fr = ((S.gType == GR_BOARD || S.gType == GR_CROOK || S.gType == GR_SMITH) ? 1.4f : 0.9f) + ((R.kind == RK_LEDGE || R.kind == RK_BENCH) ? 0.4f : 0.f);
    S.gSpeed -= signf(S.gSpeed) * std::min(std::fabs(S.gSpeed), fr * dt);
    S.segT += S.gSpeed * dt / L;
    bool exitEnd = false;
    while (S.segT > 1.f) {
        if (S.seg + 2 < (int)R.p.size()) { float rem = (S.segT - 1.f) * L; S.seg++; a = R.p[S.seg]; b = R.p[S.seg + 1]; V3 nd = norm(b - a); if (dot(nd, d) < 0.985f) S.gKink = true; d = nd; L = std::max(len(b - a), 0.01f); S.segT = rem / L; }
        else { S.segT = 1.f; exitEnd = true; break; }
    }
    while (S.segT < 0.f) {
        if (S.seg > 0) { float rem = -S.segT * L; S.seg--; a = R.p[S.seg]; b = R.p[S.seg + 1]; V3 nd = norm(b - a); if (dot(nd, d) < 0.985f) S.gKink = true; d = nd; L = std::max(len(b - a), 0.01f); S.segT = 1.f - rem / L; }
        else { S.segT = 0.f; exitEnd = true; break; }
    }
    S.pos = lerp3(a, b, S.segT);
    V3 travel = d * signf(S.gSpeed);
    V3 th = flat(travel); if (len2(th) > 1e-4f) S.heading = std::atan2(th.z, th.x);
    S.vel = travel * std::fabs(S.gSpeed);
    S.gTime += dt; S.gDist += std::fabs(S.gSpeed) * dt;
    if (S.gIdx >= 0 && S.gIdx < (int)g_combo.list.size()) g_combo.list[S.gIdx].pts = GRIND_PTS[S.gType] + 140 * S.gTime;
    // balance
    float input = (in.r ? 1.f : 0.f) - (in.l ? 1.f : 0.f);
    S.balNoise += (g_rng.f() - 0.5f) * dt * 8.f; S.balNoise *= (1 - dt * 0.8f);
    S.balV += ((1.5f + S.gTime * 0.15f) * S.bal + S.balNoise * (1.0f + S.gTime * 0.12f) - input * 3.8f) * dt;
    S.balV *= (1 - dt * 1.2f); S.bal += S.balV * dt;
    S.crouch = approach(S.crouch, 0.35f, 8.f, dt);
    // sparks / wax dust
    bool metal = (R.kind == RK_HANDRAIL || R.kind == RK_CURB || R.kind == RK_BAYRAIL || R.kind == RK_COPING);
    if (metal) { for (int k = 0; k < 3; k++) emit(S.pos + V3(0, 0.02f, 0), -travel * g_rng.r(1.5f, 4.f) + V3(g_rng.r(-1.2f, 1.2f), g_rng.r(0.5f, 2.5f), g_rng.r(-1.2f, 1.2f)), g_rng.r(0.2f, 0.45f), 0.012f, rgb(1.f, g_rng.r(0.6f, 0.85f), 0.3f), PM_ADD, 9.8f); }
    else if (g_rng.chance(0.4f)) emit(S.pos + V3(0, 0.02f, 0), V3(g_rng.r(-0.3f, 0.3f), 0.3f, g_rng.r(-0.3f, 0.3f)), 0.5f, 0.05f, rgb(0.85f, 0.82f, 0.78f, 0.4f), PM_SOFT, 0, 1.f, 0.2f);
    if (std::fabs(S.bal) >= 1.f) { V3 side = cross(travel, V3(0, 1, 0)); leaveGrind(travel * std::fabs(S.gSpeed) + side * (S.bal * 1.5f), false); skaterBail("FELL OFF THE RAIL"); return; }
    // pop out / flip out
    if (in.space && !S.charging) { S.charging = true; S.charge = 0; }
    if (S.charging) S.charge = std::min(1.f, S.charge + dt / 0.55f);
    if ((S.charging && !in.space) || in.flipP) {
        float steer = input; V3 side = cross(travel, V3(0, 1, 0));
        float ch = std::max(S.charge, 0.3f); S.charging = false; S.charge = 0;
        leaveGrind(travel * std::fabs(S.gSpeed) + V3(0, 4.4f + 2.0f * ch, 0) + side * (steer * 1.6f), true);
        sfx(SFX_POP, 0.9f, 1.05f); g_sk.popEvent = true;
        if (in.flipP) { int dk = dirKeyType(in, 0); startFlip(dk == 0 ? FL_KICK : dk == 3 ? FL_HEEL : dk == 4 ? FL_SHUV : (dk == 1 || dk == 6) ? FL_TRE : FL_IMPOSSIBLE); }
        return;
    }
    if (exitEnd) { leaveGrind(travel * std::fabs(S.gSpeed) + V3(0, 1.0f, 0), false); return; }
    if (std::fabs(S.gSpeed) < 0.35f) { V3 side = cross(travel, V3(0, 1, 0)); leaveGrind(side * (S.bal >= 0 ? 1.2f : -1.2f) + V3(0, 0.5f, 0), false); }
}

static void updateBail(float dt) {
    S.bailT += dt;
    S.rag.step(dt);
    // board tumble
    S.bbVel.y -= GRAV * dt; S.bbPos += S.bbVel * dt;
    float gh = (S.bbPos.z < SEAWALL_Z) ? WATER_Y : groundAt(S.bbPos.x, S.bbPos.z, S.bbPos.y + 0.5f).h;
    if (S.bbPos.y < gh + 0.05f) { S.bbPos.y = gh + 0.05f; if (S.bbVel.y < 0) S.bbVel.y *= -0.35f; S.bbVel.x *= 0.85f; S.bbVel.z *= 0.85f; S.bbW *= 0.8f; if (std::fabs(S.bbVel.y) > 1.5f) sfx(SFX_LAND, 0.35f, 1.4f); }
    float wl = len(S.bbW); if (wl > 1e-3f) S.bbQ = qnormz(qmul(qaxis(S.bbW / wl, wl * dt), S.bbQ));
    if (S.bailT > 2.6f) {
        V3 p = S.rag.p[RJ_PELVIS];
        bool bad = p.z < SEAWALL_Z + 0.5f || blockedAt(p.x, p.z, groundAt(p.x, p.z, p.y + 0.5f).h, 0.3f) || inPit(p.x, p.z) == false ? false : false;
        if (p.z < SEAWALL_Z + 0.5f || outOfBounds(p.x, p.z)) bad = true;
        V3 sp = bad ? S.lastSafe : V3(p.x, groundAt(p.x, p.z, p.y + 0.5f).h, p.z);
        if (!bad && blockedAt(sp.x, sp.z, sp.y, 0.3f)) sp = S.lastSafe;
        float h = S.heading;
        resetSkaterAt(sp, h);
        g_frame += 0;
    }
}

static void computePose(float dt);
static void updateSkater(float dt, const Input& in) {
    g_sk.popEvent = false;
    S.boostCool -= dt;
    S.squash = approach(S.squash, 0.f, 6.f, dt);
    switch (S.st) {
        case ST_GROUND: updateGround(dt, in); break;
        case ST_AIR: updateAir(dt, in); break;
        case ST_GRIND: updateGrind(dt, in); break;
        case ST_BAIL: updateBail(dt); break;
    }
    // letters
    for (auto& L : g_letters) {
        if (L.got) continue;
        if (len(S.pos + V3(0, 0.9f, 0) - L.p) < 1.25f && S.st != ST_BAIL) {
            L.got = true; g_lettersGot++; sfx(SFX_LETTER, 1.f, 1.f + 0.08f * g_lettersGot);
            popup(std::string("LETTER ") + L.c + "!", hexc(0xffd23f), 1);
            if (g_lettersGot == 5) { g_score += 5000; popup("S-K-A-T-E COMPLETE!  +5000", hexc(0xffd23f), 2); pedsCheer(5000); }
        }
    }
    g_sk.pos = S.pos; g_sk.vel = (S.st == ST_GROUND) ? S.fwd() * S.speed : S.vel; g_sk.air = S.st == ST_AIR; g_sk.grounded = S.st == ST_GROUND;
    g_sk.bailing = S.st == ST_BAIL; g_sk.speed = (S.st == ST_GROUND) ? std::fabs(S.speed) : len(S.vel); g_sk.onDyn = S.onDyn;
    if (S.st == ST_BAIL) g_sk.speed = 0;
    computePose(dt);
}

// Build the render pose from the simulation state
static void computePose(float dt) {
    SkPose& P = S.pose;
    P.popEvt = g_sk.popEvent && S.st == ST_AIR; P.landEvt = false;
    P.state = S.st; P.speed = g_sk.speed; P.vel = g_sk.vel; P.bail = S.st == ST_BAIL;
    if (P.bail) {
        for (int i = 0; i < RJ_N; i++) P.rag[i] = S.rag.p[i];
        P.bailBoardPos = S.bbPos; P.bailBoardQ = S.bbQ; P.pos = S.rag.p[RJ_PELVIS]; P.sparks = false;
        return;
    }
    V3 f = S.fwd();
    V3 U(0, 1, 0);
    if (S.st == ST_GROUND || S.st == ST_GRIND) {
        if (S.st == ST_GROUND) U = norm(V3(-S.surf.gx, 1, -S.surf.gz));
    }
    // smooth up vector
    P.U = norm(lerp3(P.U, U, std::min(1.f, dt * (S.st == ST_AIR ? 3.f : 18.f))));
    V3 Lv = norm(f - P.U * dot(f, P.U));
    P.L = Lv; P.pos = S.pos;
    V3 Sd = cross(P.L, P.U);
    // body-frame yaw offsets (boardslide / powerslide)
    float yawOff = 0, pitch = 0, roll = 0; V3 offs;
    P.grindType = (S.st == ST_GRIND) ? S.gType : -1;
    P.railKind = (S.st == ST_GRIND) ? g_rails[S.rail].kind : -1;
    if (S.st == ST_GRIND) {
        switch (S.gType) {
            case GR_50: pitch = 0.22f; offs = P.L * 0.22f; break;
            case GR_NOSE: pitch = -0.22f; offs = P.L * -0.22f; break;
            case GR_BOARD: yawOff = PI / 2; break;
            case GR_CROOK: yawOff = 0.35f; pitch = -0.28f; offs = P.L * -0.24f; break;
            case GR_SMITH: yawOff = -0.3f; pitch = 0.25f; roll = -0.3f; offs = P.L * 0.22f + Sd * 0.06f; break;
            default: break;
        }
    }
    P.slide = S.slideAmt; P.slideDir = S.slideDir;
    yawOff += S.slideAmt * S.slideDir * (PI / 2) * 0.9f;
    P.manualAmt = approach(P.manualAmt, S.manual ? (float)S.manualType : 0.f, 10.f, dt);
    pitch += P.manualAmt * 0.24f;
    Q base = qbasis(P.L, P.U, Sd);
    Q yq = qaxis(P.U, -yawOff);
    Q bodyQ = qmul(yq, base);
    V3 bL = qrot(bodyQ, V3(1, 0, 0)), bU = qrot(bodyQ, V3(0, 1, 0)), bS = qrot(bodyQ, V3(0, 0, 1));
    Q tilt = qmul(qaxis(bS, pitch), qaxis(bL, roll));
    Q baseQ = qmul(tilt, bodyQ);
    float lift = 0;
    if (S.st == ST_AIR) lift = 0.12f * sat(S.airT * 4.f) + S.grabBlend * 0.28f;
    V3 basePos = S.pos + offs + bU * lift;
    if (std::fabs(P.manualAmt) > 0.01f) basePos += bU * (std::fabs(P.manualAmt) * 0.06f) + bL * (-0.04f * P.manualAmt);
    if (S.st == ST_GRIND) basePos += bU * 0.02f;
    // flip rotation
    Q trick;
    P.flipLift = approach(P.flipLift, S.flip >= 0 ? 1.f : 0.f, 16.f, dt);
    if (S.flip >= 0) {
        float p = sat(S.flipT / S.flipDur); float e = 1.f - (1.f - p) * (1.f - p);
        float mult = S.flipDouble ? 2.f : 1.f;
        float rollA = 0, yawA = 0, pitchA = 0;
        switch (S.flip) {
            case FL_KICK: rollA = -TAU * mult; break;
            case FL_HEEL: rollA = TAU * mult; break;
            case FL_SHUV: yawA = PI * mult; break;
            case FL_TRE: rollA = -TAU * mult; yawA = TAU * mult; break;
            case FL_IMPOSSIBLE: pitchA = TAU * mult; break;
        }
        trick = qmul(qaxis(bU, yawA * e), qmul(qaxis(bL, rollA * e), qaxis(bS, pitchA * e)));
    }
    Q gtilt;
    if (S.grabBlend > 0.01f) gtilt = qaxis(bL, (S.grab == 1 || S.grab == 2 ? 0.25f : -0.25f) * S.grabBlend);
    P.baseQ = qmul(gtilt, baseQ); P.basePos = basePos;
    V3 pivot = basePos + qrot(P.baseQ, V3(0, 0.1f, 0));
    P.boardQ = qmul(trick, P.baseQ);
    P.boardPos = pivot - qrot(P.boardQ, V3(0, 0.1f, 0));
    P.crouch = S.crouch; P.lean = S.lean; P.brake = S.brake; P.grabBlend = S.grabBlend; P.grabType = S.grab >= 0 ? S.grab : P.grabType;
    P.pushPh = (S.pushT >= 0) ? sat(S.pushT / 0.6f) : -1.f;
    P.armsUp = approach(P.armsUp, (S.st == ST_GRIND || S.manual) ? 1.f : (S.st == ST_AIR ? 0.4f : 0.f), 6.f, dt);
    P.balance = (S.st == ST_GRIND || S.manual) ? S.bal : 0.f;
    P.squash = S.squash; P.wheelRot = S.wheelRot;
    P.sparks = S.st == ST_GRIND && (P.railKind == RK_HANDRAIL || P.railKind == RK_CURB || P.railKind == RK_BAYRAIL);
    P.twist = yawOff;
}

// ---------------------------------------------------------------------------
//  SKATER RIG + BOARD RENDERING (procedural IK animation)
// ---------------------------------------------------------------------------
static Mesh g_boardMesh;       // deck + trucks in board-local space (+x nose, +y up, +z toe side)
static const float DECK_Y = 0.105f, WHEEL_R = 0.027f, TRUCK_X = 0.205f, WHEEL_Z = 0.086f;

static float deckHalfW(float x) {
    float ax = std::fabs(x);
    if (ax <= 0.30f) return 0.105f;
    float t = (ax - 0.30f) / 0.10f; return std::max(0.03f, 0.105f * std::sqrt(std::max(0.f, 1.f - t * t)));
}
static float deckYAt(float x) {
    if (x < -0.31f) { float t = (-0.31f - x) / 0.09f; return DECK_Y + 0.034f * t * t + 0.012f * t; }
    if (x > 0.30f) { float t = (x - 0.30f) / 0.10f; return DECK_Y + 0.036f * t * t + 0.01f * t; }
    return DECK_Y;
}
static void buildBoardMesh() {
    Mesh& M = g_boardMesh; M.clear();
    const int N = 28; const float th = 0.012f;
    V4 white(1, 1, 1, 1), ply = hexc(0xd9b382), plyDark = hexc(0xa8774a);
    UVR g = g_uv.deckGrip, b = g_uv.deckBottom;
    for (int i = 0; i < N; i++) {
        float x0 = -0.40f + 0.80f * i / N, x1 = -0.40f + 0.80f * (i + 1) / N;
        float w0 = deckHalfW(x0), w1 = deckHalfW(x1), y0 = deckYAt(x0), y1 = deckYAt(x1);
        float u0 = (x0 + 0.4f) / 0.8f, u1 = (x1 + 0.4f) / 0.8f;
        float gu0 = lerpf(g.u0, g.u1, u0), gu1 = lerpf(g.u0, g.u1, u1);
        float bu0 = lerpf(b.u0, b.u1, u0), bu1 = lerpf(b.u0, b.u1, u1);
        float gv0 = lerpf(g.v0, g.v1, 0.5f - w0 / 0.22f), gv1 = lerpf(g.v0, g.v1, 0.5f + w0 / 0.22f);
        float gv0b = lerpf(g.v0, g.v1, 0.5f - w1 / 0.22f), gv1b = lerpf(g.v0, g.v1, 0.5f + w1 / 0.22f);
        float bv0 = lerpf(b.v0, b.v1, 0.5f - w0 / 0.22f), bv1 = lerpf(b.v0, b.v1, 0.5f + w0 / 0.22f);
        float bv0b = lerpf(b.v0, b.v1, 0.5f - w1 / 0.22f), bv1b = lerpf(b.v0, b.v1, 0.5f + w1 / 0.22f);
        // top (grip) — CCW seen from +y
        M.quad(V3(x0, y0 + th, w0), V3(x1, y1 + th, w1), V3(x1, y1 + th, -w1), V3(x0, y0 + th, -w0), white, M_TEX,
               V2(gu0, gv1), V2(gu1, gv1b), V2(gu1, gv0b), V2(gu0, gv0));
        // bottom (graphic) — CCW seen from -y
        M.quad(V3(x0, y0, -w0), V3(x1, y1, -w1), V3(x1, y1, w1), V3(x0, y0, w0), white, M_TEX,
               V2(bu0, bv0), V2(bu1, bv0b), V2(bu1, bv1b), V2(bu0, bv1));
        // edges
        M.quad(V3(x0, y0, w0), V3(x1, y1, w1), V3(x1, y1 + th, w1), V3(x0, y0 + th, w0), ply, M_PLAIN);
        M.quad(V3(x1, y1, -w1), V3(x0, y0, -w0), V3(x0, y0 + th, -w0), V3(x1, y1 + th, -w1), plyDark, M_PLAIN);
    }
    // nose / tail caps
    M.quad(V3(0.4f, deckYAt(0.4f), -0.03f), V3(0.4f, deckYAt(0.4f), 0.03f), V3(0.4f, deckYAt(0.4f) + th, 0.03f), V3(0.4f, deckYAt(0.4f) + th, -0.03f), ply, M_PLAIN);
    M.quad(V3(-0.4f, deckYAt(-0.4f), 0.03f), V3(-0.4f, deckYAt(-0.4f), -0.03f), V3(-0.4f, deckYAt(-0.4f) + th, -0.03f), V3(-0.4f, deckYAt(-0.4f) + th, 0.03f), ply, M_PLAIN);
    // trucks
    V4 metal = hexc(0xc9ccd1), bush = hexc(0xffcc33), bolt = hexc(0x333333);
    for (int k = -1; k <= 1; k += 2) {
        float x = TRUCK_X * k;
        M.boxAt(V3(x, DECK_Y - 0.006f, 0), V3(0.032f, 0.006f, 0.028f), metal, M_METAL);                 // baseplate
        M.limb(V3(x, DECK_Y - 0.012f, 0), V3(x - 0.012f * k, 0.06f, 0), 0.012f, 0.014f, bush, M_PLAIN, 8);  // kingpin / bushing
        M.limb(V3(x - 0.012f * k, 0.052f, -0.06f), V3(x - 0.012f * k, 0.052f, 0.06f), 0.014f, 0.014f, metal, M_METAL, 8); // hanger
        M.boxAt(V3(x - 0.012f * k, 0.042f, 0), V3(0.012f, 0.016f, 0.03f), metal, M_METAL);
        M.limb(V3(x - 0.012f * k, WHEEL_R, -0.105f), V3(x - 0.012f * k, WHEEL_R, 0.105f), 0.0045f, 0.0045f, metal, M_METAL, 6); // axle
        for (int s = -1; s <= 1; s += 2) M.boxAt(V3(x + 0.02f * s, DECK_Y + 0.0135f, 0.0f), V3(0.004f, 0.0015f, 0.004f), bolt, M_PLAIN);
    }
}
static void drawWheels(Mesh& D, const M4& bm, float rot, V4 col) {
    for (int k = -1; k <= 1; k += 2)
        for (int s = -1; s <= 1; s += 2) {
            V3 c(TRUCK_X * k - 0.012f * k, WHEEL_R, WHEEL_Z * s);
            M4 wm = bm * m4trans(c) * m4rotZ(-rot) * m4rotX(PI / 2) * m4trans(V3(0, -0.017f, 0));
            D.cyl(wm, WHEEL_R * 0.92f, WHEEL_R * 0.92f, 0.034f, 12, col, M_PLAIN, true);
            D.cyl(wm * m4trans(V3(0, -0.001f, 0)), WHEEL_R, WHEEL_R, 0.026f, 12, col, M_PLAIN, false);
            D.box(wm * m4trans(V3(WHEEL_R * 0.6f, 0.017f, 0)), V3(0.006f, 0.0185f, 0.004f), hexc(0x8a6d3b), M_PLAIN); // logo stripe shows spin
            D.cyl(wm * m4trans(V3(0, -0.002f, 0)), 0.011f, 0.011f, 0.038f, 8, hexc(0x444444), M_METAL, true);    // bearing
        }
}

static V3 ikKnee(const V3& hip, const V3& ankle, float l1, float l2, const V3& pole) {
    V3 d = ankle - hip; float L = len(d); if (L < 1e-4f) return hip + pole * l1;
    V3 dir = d / L;
    if (L >= l1 + l2 - 1e-3f) return hip + dir * (l1 * L / (l1 + l2)) + pole * 0.01f;
    float a = (l1 * l1 - l2 * l2 + L * L) / (2.f * L); float h = std::sqrt(std::max(0.f, l1 * l1 - a * a));
    V3 p = pole - dir * dot(pole, dir); float pl = len(p); p = pl > 1e-4f ? p / pl : V3(0, 1, 0);
    return hip + dir * a + p * h;
}
static V3 ikElbow(const V3& sh, const V3& hand, float l1, float l2, const V3& pole) { return ikKnee(sh, hand, l1, l2, pole); }

static Look g_skLook;
static void initSkaterLook() {
    g_skLook.skin = hexc(0xc68c63); g_skLook.shirt = hexc(0xf2a541); g_skLook.pants = hexc(0x2f3e5c); g_skLook.shoes = hexc(0x1d1d1f);
    g_skLook.hair = hexc(0x2b1b12); g_skLook.hat = hexc(0xd7263d); g_skLook.hatType = 2; g_skLook.hoodie = true; g_skLook.longHair = false; g_skLook.acc = 0;
}

static void ragToJoints(const V3* p, Joints& J) {
    J.head = p[RJ_HEAD]; J.neck = p[RJ_NECK]; J.chest = p[RJ_CHEST]; J.pelvis = p[RJ_PELVIS];
    J.sh[0] = p[RJ_SHL]; J.el[0] = p[RJ_ELL]; J.ha[0] = p[RJ_HAL]; J.sh[1] = p[RJ_SHR]; J.el[1] = p[RJ_ELR]; J.ha[1] = p[RJ_HAR];
    J.hip[0] = p[RJ_HIPL]; J.kn[0] = p[RJ_KNL]; J.an[0] = p[RJ_ANL]; J.hip[1] = p[RJ_HIPR]; J.kn[1] = p[RJ_KNR]; J.an[1] = p[RJ_ANR];
    J.up = norm(J.neck - J.pelvis);
    V3 sa = J.sh[1] - J.sh[0]; V3 f = cross(sa, J.up); J.fwd = len2(f) > 1e-6f ? norm(f) : V3(1, 0, 0);
    for (int i = 0; i < 2; i++) { V3 sh = norm(J.an[i] - J.kn[i]); V3 t = norm(J.fwd - sh * dot(J.fwd, sh)); J.toe[i] = J.an[i] + t * 0.16f; }
}

// Build skeleton joints for a pose (index 0 = back/tail side limb, 1 = front/nose side)
void poseToJoints(const SkPose& P, Joints& J) {
    if (P.bail) { ragToJoints(P.rag, J); return; }
    V3 U = P.U;
    V3 bx = qrot(P.baseQ, V3(1, 0, 0));
    V3 L = norm(bx - U * dot(bx, U)); V3 S = cross(L, U);
    auto bpt = [&](float x, float y, float z) { return P.basePos + qrot(P.baseQ, V3(x, y, z)); };
    V3 boardUp = qrot(P.baseQ, V3(0, 1, 0)), boardS = qrot(P.baseQ, V3(0, 0, 1)), boardL = qrot(P.baseQ, V3(1, 0, 0));
    float cr = P.crouch;
    // --- feet ---
    V3 an[2], toeDir[2];
    an[0] = bpt(-0.20f, DECK_Y + 0.07f, 0.0f); an[1] = bpt(0.15f, DECK_Y + 0.07f, 0.01f);
    toeDir[0] = norm(boardS - boardL * 0.15f); toeDir[1] = norm(boardS + boardL * 0.35f);
    // flip: feet lift and the front foot flicks off an edge
    if (P.flipLift > 0.01f) {
        float fl = P.flipLift;
        an[0] += boardUp * (0.10f * fl); an[1] += boardUp * (0.16f * fl);
        float side = 0.f;
        if (P.state == ST_AIR) side = (P.grabType == 0) ? 0.f : 0.f;
        an[1] += boardL * (0.08f * fl) + boardS * (side * fl);
    }
    // grab: knees tuck (board is lifted towards body in computePose)
    // push: back foot to the ground on the toe side
    float groundY = 0.07f;
    if (P.pushPh >= 0 && P.state == ST_GROUND) {
        float p = P.pushPh; V3 g0 = P.basePos + S * 0.21f + U * groundY;
        V3 onBoard = an[0];
        V3 plant = g0 + L * 0.12f, endp = g0 - L * 0.55f;
        V3 foot;
        if (p < 0.22f) { float t = smooth01(p / 0.22f); foot = lerp3(onBoard, plant, t) + U * (std::sin(t * PI) * 0.08f); }
        else if (p < 0.62f) { float t = (p - 0.22f) / 0.40f; foot = lerp3(plant, endp, t); }
        else { float t = smooth01((p - 0.62f) / 0.38f); foot = lerp3(endp, onBoard, t) + U * (std::sin(t * PI) * 0.16f); }
        an[0] = foot; toeDir[0] = norm(L * 0.9f + S * 0.2f);
        toeDir[1] = norm(L * 0.85f + S * 0.35f); an[1] = bpt(0.08f, DECK_Y + 0.07f, 0.0f);
    }
    if (P.brake > 0.05f && P.state == ST_GROUND && P.pushPh < 0) {
        V3 drag = P.basePos - L * 0.48f + S * 0.12f + U * groundY;
        an[0] = lerp3(an[0], drag, P.brake); toeDir[0] = norm(lerp3(toeDir[0], L * 0.6f + S * 0.5f, P.brake));
    }
    // --- pelvis / torso ---
    float pelH = 0.93f - cr * 0.42f - P.squash * 0.2f;
    float manual = P.manualAmt;
    V3 mid = (an[0] + an[1]) * 0.5f;
    if (P.pushPh >= 0 && P.state == ST_GROUND) mid = an[1] * 0.75f + an[0] * 0.25f;
    V3 basePel = P.basePos + U * (DECK_Y + pelH);
    V3 pelvis = basePel + (mid - P.basePos - U * dot(mid - P.basePos, U)) - L * 0.03f - S * (0.03f + 0.04f * cr)
                + S * (P.lean * 0.10f) - L * (0.10f * manual) + S * (P.balance * 0.05f * (P.state == ST_GRIND ? 1.f : 0.f));
    if (P.pushPh >= 0 && P.state == ST_GROUND) pelvis -= U * 0.06f;
    if (P.grabBlend > 0.01f) pelvis += U * (0.12f * P.grabBlend);
    float tw = 0.32f + ((P.pushPh >= 0 && P.state == ST_GROUND) ? 0.75f : 0.f) + P.slide * 0.2f;
    V3 chestUp = norm(U + S * (0.12f + 0.42f * cr + 0.25f * P.grabBlend) + L * (0.10f * manual) + S * (P.lean * 0.18f) + L * (P.balance * 0.25f * std::fabs(manual)));
    if (P.pushPh >= 0 && P.state == ST_GROUND) chestUp = norm(chestUp + L * 0.25f);
    V3 chest = pelvis + chestUp * 0.45f;
    V3 shAxis = norm(L * std::cos(tw) - S * std::sin(tw));
    V3 hipAxis = norm(L * std::cos(tw * 0.45f) - S * std::sin(tw * 0.45f));
    J.pelvis = pelvis; J.chest = chest; J.up = chestUp;
    J.neck = chest + chestUp * 0.10f;
    V3 look = norm(L * 0.80f + S * 0.45f);
    J.head = J.neck + norm(chestUp + look * 0.15f) * 0.14f;
    J.fwd = norm(look - chestUp * dot(look, chestUp));
    J.sh[0] = chest - shAxis * 0.19f - chestUp * 0.02f; J.sh[1] = chest + shAxis * 0.19f - chestUp * 0.02f;
    J.hip[0] = pelvis - hipAxis * 0.10f; J.hip[1] = pelvis + hipAxis * 0.10f;
    // --- legs (two-bone IK, knees bend towards the toe side and nose/tail) ---
    for (int i = 0; i < 2; i++) {
        V3 pole = norm(S * 1.0f + L * (i ? 0.35f : -0.25f) + U * 0.1f);
        if (P.pushPh >= 0 && i == 0) pole = norm(L * 0.8f + S * 0.4f);
        float l1 = 0.45f, l2 = 0.44f;
        V3 d = an[i] - J.hip[i]; float dl = len(d);
        if (dl > l1 + l2 - 0.01f) { J.hip[i] += norm(d) * (dl - (l1 + l2 - 0.01f)); }
        J.an[i] = an[i];
        J.kn[i] = ikKnee(J.hip[i], an[i], l1, l2, pole);
        J.toe[i] = an[i] + toeDir[i] * 0.16f - boardUp * 0.035f;
    }
    // --- arms ---
    float au = P.armsUp;
    for (int i = 0; i < 2; i++) {
        float sg = i ? 1.f : -1.f;
        V3 out = shAxis * sg;
        V3 hRelax = J.sh[i] + (-chestUp * 0.48f + out * 0.12f + S * 0.10f);
        if (P.pushPh >= 0 && P.state == ST_GROUND) { float sw = std::sin(P.pushPh * TAU) * sg; hRelax += L * (0.18f * sw); }
        V3 hBal = J.sh[i] + norm(out * 0.95f - chestUp * 0.12f + S * 0.12f) * 0.52f;
        float tilt = P.balance * 0.35f * sg;
        hBal += chestUp * tilt;
        V3 hand = lerp3(hRelax, hBal, au);
        if (P.state == ST_AIR && P.grabBlend < 0.05f) hand += chestUp * (0.12f * au) + S * 0.05f;
        J.ha[i] = hand;
        J.el[i] = ikElbow(J.sh[i], hand, 0.28f, 0.26f, norm(-chestUp * 0.6f + out * 0.6f - S * 0.3f));
    }
    // grab: one hand to the board
    if (P.grabBlend > 0.01f) {
        int hi = 0; V3 tgt;
        switch (P.grabType) {
            case 0: hi = 0; tgt = P.boardPos + qrot(P.boardQ, V3(0.0f, DECK_Y + 0.006f, 0.11f)); break;   // indy: back hand toe edge
            case 1: hi = 1; tgt = P.boardPos + qrot(P.boardQ, V3(-0.02f, DECK_Y + 0.006f, -0.11f)); break; // melon: front hand heel edge
            case 2: hi = 0; tgt = P.boardPos + qrot(P.boardQ, V3(-0.08f, DECK_Y + 0.006f, -0.11f)); break; // stalefish: back hand heel edge
            case 3: hi = 1; tgt = P.boardPos + qrot(P.boardQ, V3(0.36f, DECK_Y + 0.02f, 0.0f)); break;   // nosegrab
            default: hi = 0; tgt = P.boardPos + qrot(P.boardQ, V3(-0.37f, DECK_Y + 0.02f, 0.0f)); break; // tailgrab
        }
        J.ha[hi] = lerp3(J.ha[hi], tgt, P.grabBlend);
        V3 out = shAxis * (hi ? 1.f : -1.f);
        J.el[hi] = ikElbow(J.sh[hi], J.ha[hi], 0.28f, 0.26f, norm(out * 0.7f + chestUp * 0.2f + S * 0.3f));
        // the free arm goes up for style
        int fi = 1 - hi; V3 o2 = shAxis * (fi ? 1.f : -1.f);
        J.ha[fi] = lerp3(J.ha[fi], J.sh[fi] + norm(o2 * 0.7f + chestUp * 0.7f) * 0.52f, P.grabBlend);
        J.el[fi] = ikElbow(J.sh[fi], J.ha[fi], 0.28f, 0.26f, norm(-chestUp * 0.3f + o2));
    }
}

static void drawSkater(Mesh& D, const SkPose& P) {
    Joints J; poseToJoints(P, J);
    drawBody(D, J, g_skLook);
    // hoodie hood + backpack-less tee details
    V3 side = norm(cross(J.fwd, J.up));
    D.ellipsoid(m4basis(J.fwd, J.up, side, J.neck - J.fwd * 0.07f + J.up * 0.01f), V3(0.07f, 0.06f, 0.12f), mulc(g_skLook.shirt, 0.85f), M_PLAIN, 8, 5);
    // board
    Q bq = P.bail ? P.bailBoardQ : P.boardQ; V3 bp = P.bail ? P.bailBoardPos : P.boardPos;
    M4 bm = qmat(bq, bp);
    D.append(g_boardMesh, bm);
    drawWheels(D, bm, P.wheelRot, hexc(0xf4efe1));
}

// ---------------------------------------------------------------------------
//  PROCEDURAL AUDIO: SDL callback synth (one-shots, rolling/grind loops,
//  ambience and a toggleable lo-fi boom-bap beat)
// ---------------------------------------------------------------------------
static const int AUDIO_RATE = 44100;
static SDL_AudioDeviceID g_audioDev = 0; static bool g_audioOffline = false;
struct Voice { int id; float t, vol, pitch, pan, dur; uint32_t seed; float s1, s2, s3; bool alive; };
struct AudioShared {
    Voice voices[48];
    float roll = 0, rollRough = 0, grind = 0, grindMetal = 1, slide = 0, wind = 0, waves = 0, city = 0.25f, master = 0.9f;
    bool beat = true; bool muffle = false;
};
static AudioShared g_au;            // guarded by SDL_LockAudioDevice
static const float SFX_DUR[SFX_COUNT] = {0.16f, 0.32f, 1.6f, 0.75f, 0.5f, 0.35f, 0.9f, 0.7f, 0.8f, 0.8f, 1.6f, 0.55f, 0.7f, 0.7f, 1.8f, 0.55f, 2.2f, 0.18f, 0.22f, 0.6f, 0.04f, 0.22f};

struct AState {
    uint32_t rng = 22222u; double t = 0;
    float rollLP = 0, rollHP = 0, rollTick = 0, tickEnv = 0, grindBP1 = 0, grindBP2 = 0, slideBP1 = 0, slideBP2 = 0, windLP = 0, windLP2 = 0, waveLP = 0, cityLP = 0;
    float sRoll = 0, sGrind = 0, sSlide = 0, sWind = 0, sWaves = 0;
    float beatLP = 0, beatLPR = 0, crackle = 0; double beatT = 0;
    float delayL[22050], delayR[22050]; int dpos = 0;
};
static AState g_as;
static inline float frand(uint32_t& s) { s ^= s << 13; s ^= s >> 17; s ^= s << 5; return (s & 0xffffff) / 8388608.f - 1.f; }

static float voiceSample(Voice& v, float dt) {
    float t = v.t, p = v.pitch; float o = 0;
    auto env = [&](float a, float d) { return t < a ? t / a : std::exp(-(t - a) / d); };
    auto sn = [&](float f) { return std::sin(TAU * f * t); };
    float n = frand(v.seed);
    switch (v.id) {
        case SFX_POP: { float f = 140.f * p * (1.f + 2.5f * std::exp(-t * 60.f)); o = std::sin(TAU * f * t) * std::exp(-t * 28.f) * 0.9f;
            v.s1 += (n - v.s1) * 0.6f; o += (n - v.s1) * std::exp(-t * 90.f) * 1.1f; break; }
        case SFX_LAND: { float f = 70.f * p * (1.f + std::exp(-t * 40.f)); o = std::sin(TAU * f * t) * std::exp(-t * 14.f);
            v.s1 += (n - v.s1) * 0.25f; o += v.s1 * std::exp(-t * 18.f) * 1.4f; break; }
        case SFX_BELL: { float sum = 0;
            for (int k = 0; k < 2; k++) { float tt = t - k * 0.28f; if (tt < 0) continue; float e = std::exp(-tt * 3.2f) * std::min(1.f, tt * 400.f);
                sum += (std::sin(TAU * 1180.f * p * tt) * 0.6f + std::sin(TAU * 1180.f * 2.76f * p * tt) * 0.25f + std::sin(TAU * 1180.f * 5.4f * p * tt) * 0.12f) * e; }
            o = sum * 0.6f; break; }
        case SFX_CHIME: { const float notes[3] = {1046.5f, 1318.5f, 1568.f}; float sum = 0;
            for (int k = 0; k < 3; k++) { float tt = t - k * 0.13f; if (tt < 0) continue; sum += std::sin(TAU * notes[k] * p * tt) * std::exp(-tt * 5.f) * std::min(1.f, tt * 300.f); }
            o = sum * 0.35f; break; }
        case SFX_CAUTION: { float g = std::fmod(t, 0.25f) < 0.12f ? 1.f : 0.f; o = (std::sin(TAU * 960.f * p * t) > 0 ? 0.25f : -0.25f) * g * std::exp(-t * 2.f); break; }
        case SFX_BOTBEEP: { float f = t < 0.12f ? 1500.f : (t > 0.17f ? 2050.f : 0.f); o = f > 0 ? std::sin(TAU * f * p * t) * 0.3f * std::exp(-std::fmod(t, 0.17f) * 12.f) : 0.f; break; }
        case SFX_BOTSAD: { float f = 900.f * p * std::exp(-t * 1.6f) * (1.f + 0.05f * std::sin(TAU * 9.f * t)); v.s1 += TAU * f * dt;
            o = (std::sin(v.s1) * 0.7f + (std::sin(v.s1) > 0 ? 0.15f : -0.15f)) * 0.35f * std::min(1.f, t * 50.f) * std::exp(-t * 1.5f); break; }
        case SFX_PIGEON: { float e = 0; float f = 380.f * p; float tt = std::fmod(t, 0.35f);
            e = std::sin(PI * std::min(1.f, tt / 0.3f)) * (t < 0.7f ? 1.f : 0.f);
            v.s1 += TAU * f * (1.f + 0.15f * std::sin(TAU * 5.f * tt)) * dt; o = std::sin(v.s1) * e * 0.3f;
            v.s2 += (n - v.s2) * 0.3f; o += v.s2 * std::exp(-t * 6.f) * 0.5f * (std::sin(TAU * 18.f * t) > 0); break; }
        case SFX_GULL: { float tt = std::fmod(t, 0.4f); float f = (1900.f - 900.f * tt / 0.4f) * p * (1.f + 0.03f * std::sin(TAU * 30.f * t));
            v.s1 += TAU * f * dt; float e = std::sin(PI * std::min(1.f, tt / 0.36f)) * (t < 0.8f ? 1.f : 0.f);
            o = (std::sin(v.s1) + 0.4f * std::sin(2 * v.s1) + 0.2f * std::sin(3 * v.s1)) * e * 0.18f; break; }
        case SFX_SPLASH: { v.s1 += (n - v.s1) * 0.35f; v.s2 += (v.s1 - v.s2) * 0.2f; o = (v.s1 - v.s2 * 0.5f) * env(0.01f, 0.18f) * 1.2f; break; }
        case SFX_GEYSER: { v.s1 += (n - v.s1) * 0.5f; o = (n - v.s1) * env(0.05f, 0.6f) * 0.9f + v.s1 * env(0.02f, 0.4f) * 0.6f; break; }
        case SFX_DING: { o = (sn(1318.5f * p) * 0.5f + sn(2637.f * p) * 0.25f + sn(1975.5f * p) * 0.2f * (t > 0.08f)) * env(0.003f, 0.18f) * 0.6f; break; }
        case SFX_LETTER: { const float notes[4] = {784.f, 988.f, 1175.f, 1568.f}; float sum = 0;
            for (int k = 0; k < 4; k++) { float tt = t - k * 0.07f; if (tt < 0) continue; float f = notes[k] * p; sum += ((std::fmod(f * tt, 1.f) < 0.5f) ? 0.25f : -0.25f) * std::exp(-tt * 7.f); }
            o = sum * 0.6f; break; }
        case SFX_BAIL: { float f = 55.f * (1.f + std::exp(-t * 30.f)); o = std::sin(TAU * f * t) * std::exp(-t * 10.f) * 1.1f;
            v.s1 += (n - v.s1) * 0.5f; o += (n - v.s1) * 0.5f * (t > 0.05f ? std::exp(-(t - 0.05f) * 4.f) : 0.f) * (0.6f + 0.4f * std::sin(TAU * 23.f * t)); break; }
        case SFX_CHEER: { v.s1 += (n - v.s1) * 0.18f; v.s2 += (v.s1 - v.s2) * 0.08f; float b = v.s1 - v.s2;
            float vow = 0.6f + 0.4f * std::sin(TAU * 3.3f * t + 1.f) * std::sin(TAU * 1.7f * t);
            float tone = 0; for (int k = 0; k < 4; k++) tone += std::sin(TAU * (220.f + 37.f * k) * p * (1.f + 0.2f * t) * t + k) * 0.08f;
            o = (b * 1.6f * vow + tone * vow) * (t < 0.15f ? t / 0.15f : std::exp(-(t - 0.15f) * 1.4f)); break; }
        case SFX_YELL: { float f = 210.f * p * (1.f + 0.35f * std::sin(PI * std::min(1.f, t / 0.45f))); v.s1 += f * dt; float saw = 2.f * (v.s1 - std::floor(v.s1)) - 1.f;
            v.s2 += (saw - v.s2) * 0.25f; v.s3 += (v.s2 - v.s3) * 0.12f; float e = std::sin(PI * std::min(1.f, t / 0.5f));
            o = (v.s2 - v.s3 * 0.6f) * e * 0.55f; break; }
        case SFX_GONG: { float sum = 0; for (int k = 0; k < 2; k++) { float tt = t - k * 0.35f; if (tt < 0) continue;
                sum += (std::sin(TAU * 520.f * p * tt) * 0.5f + std::sin(TAU * 1371.f * p * tt) * 0.3f + std::sin(TAU * 2215.f * p * tt) * 0.15f) * std::exp(-tt * 2.2f) * std::min(1.f, tt * 600.f); }
            o = sum * 0.55f; break; }
        case SFX_FLIP: { v.s1 += (n - v.s1) * (0.08f + 0.5f * t / 0.18f); o = (n - v.s1) * std::sin(PI * std::min(1.f, t / 0.18f)) * 0.35f;
            o += std::sin(TAU * 900.f * p * t) * std::exp(-t * 80.f) * 0.3f; break; }
        case SFX_GRINDSTART: { v.s1 += (n - v.s1) * 0.7f; o = (n - v.s1) * std::exp(-t * 25.f) * 0.8f + std::sin(TAU * 2400.f * p * t) * std::exp(-t * 30.f) * 0.3f + std::sin(TAU * 90.f * t) * std::exp(-t * 20.f) * 0.6f; break; }
        case SFX_COMBO: { float f = t < 0.09f ? 1568.f : 2093.f; o = (sn(f * p) * 0.5f + sn(f * 2.f * p) * 0.15f) * (t < 0.09f ? 1.f : std::exp(-(t - 0.09f) * 5.f)) * 0.45f; break; }
        case SFX_CLICK: { o = n * std::exp(-t * 300.f) * 0.5f; break; }
        case SFX_SHUTTER: { o = n * (std::exp(-t * 200.f) + (t > 0.09f ? std::exp(-(t - 0.09f) * 150.f) : 0.f)) * 0.6f; break; }
        default: break;
    }
    return o * v.vol;
}

static void audioCallback(void*, Uint8* stream, int bytes) {
    float* out = (float*)stream; int frames = bytes / (int)(sizeof(float) * 2);
    AudioShared& A = g_au; AState& S = g_as; const float dt = 1.f / AUDIO_RATE;
    const float bpm = 86.f, spb = 60.f / bpm;
    // chord progression (lo-fi 7ths): Am9, Dm9, Gmaj7(add9), Cmaj7
    static const float chords[4][4] = {{220.f, 261.6f, 329.6f, 392.f}, {146.8f, 220.f, 261.6f, 349.2f}, {196.f, 246.9f, 293.7f, 370.f}, {130.8f, 196.f, 246.9f, 329.6f}};
    static const float bassN[4] = {55.f, 73.4f, 49.f, 65.4f};
    for (int i = 0; i < frames; i++) {
        float L = 0, R = 0;
        // smooth loop params
        S.sRoll += (A.roll - S.sRoll) * 0.002f; S.sGrind += (A.grind - S.sGrind) * 0.004f; S.sSlide += (A.slide - S.sSlide) * 0.004f;
        S.sWind += (A.wind - S.sWind) * 0.0008f; S.sWaves += (A.waves - S.sWaves) * 0.0005f;
        float n1 = frand(S.rng), n2 = frand(S.rng);
        // rolling: low rumble + seam ticks
        if (S.sRoll > 0.001f) {
            S.rollLP += (n1 - S.rollLP) * (0.02f + 0.04f * A.rollRough); S.rollHP += (S.rollLP - S.rollHP) * 0.002f;
            float rum = (S.rollLP - S.rollHP) * 2.5f;
            S.rollTick += dt * (0.4f + S.sRoll * 9.f); if (S.rollTick > 1.f) { S.rollTick -= 1.f; S.tickEnv = 1.f; }
            S.tickEnv *= 0.9985f; float tick = n2 * S.tickEnv * S.tickEnv * 0.25f * (0.4f + A.rollRough);
            float v = (rum * (0.4f + 0.6f * A.rollRough) + tick) * std::min(1.f, S.sRoll) * 0.55f; L += v; R += v;
        }
        // grind
        if (S.sGrind > 0.001f) {
            float f = A.grindMetal > 0.5f ? 0.28f : 0.12f;
            S.grindBP1 += (n1 - S.grindBP1) * f; S.grindBP2 += (S.grindBP1 - S.grindBP2) * f * 0.5f; float b = S.grindBP1 - S.grindBP2;
            float ring = A.grindMetal > 0.5f ? std::sin((float)(TAU * 2350.0 * S.t)) * 0.08f * (0.7f + 0.3f * std::sin((float)(TAU * 13.0 * S.t))) : 0.f;
            float v = (b * 1.1f + ring) * S.sGrind * 0.7f; L += v; R += v;
        }
        // powerslide screech
        if (S.sSlide > 0.001f) {
            S.slideBP1 += (n2 - S.slideBP1) * 0.45f; S.slideBP2 += (S.slideBP1 - S.slideBP2) * 0.3f;
            float sq = std::sin((float)(TAU * (1150.0 + 80.0 * std::sin(TAU * 7.0 * S.t)) * S.t)) * 0.12f;
            float v = ((S.slideBP1 - S.slideBP2) * 0.8f + sq) * S.sSlide * 0.6f; L += v; R += v;
        }
        // wind
        S.windLP += (n1 - S.windLP) * 0.03f; S.windLP2 += (S.windLP - S.windLP2) * 0.03f;
        { float v = S.windLP2 * 2.f * std::min(1.f, S.sWind) * 0.5f; L += v * 0.9f; R += v; }
        // waves + city hum
        S.waveLP += (n2 - S.waveLP) * 0.012f;
        { float swell = 0.55f + 0.45f * std::sin((float)(S.t * 0.7)) * std::sin((float)(S.t * 0.23 + 1.0)); float v = S.waveLP * 3.f * swell * S.sWaves * 0.5f; L += v; R += v * 0.85f; }
        S.cityLP += (n1 - S.cityLP) * 0.004f; { float v = S.cityLP * 4.f * A.city * 0.3f + std::sin((float)(TAU * 60.0 * S.t)) * 0.004f; L += v; R += v; }
        // one-shots
        for (int k = 0; k < 48; k++) {
            Voice& v = A.voices[k]; if (!v.alive) continue;
            float s = voiceSample(v, dt);
            float pl = std::sqrt(0.5f * (1.f - v.pan)), pr = std::sqrt(0.5f * (1.f + v.pan));
            L += s * pl * 1.3f; R += s * pr * 1.3f;
            v.t += dt; if (v.t > v.dur) v.alive = false;
        }
        // beat
        if (A.beat) {
            double bt = S.beatT; double beatPos = bt / spb; int bar = (int)(beatPos / 4.0); double inBar = std::fmod(beatPos, 4.0);
            int chord = bar % 4; float b = 0;
            // swing 16ths
            double sixteenth = inBar * 4.0; int si = (int)sixteenth; double sf = sixteenth - si;
            double swingOff = (si % 2 == 1) ? 0.18 : 0.0; double st = (sf - swingOff) * spb / 4.0;
            // kick on 1, 2.5(and of 2), 3.75
            auto kickAt = [&](double beatTime) { double kt = (inBar - beatTime) * spb; if (kt < 0 || kt > 0.5) return 0.f; float f = 48.f + 90.f * (float)std::exp(-kt * 30.0); return (float)(std::sin(TAU * f * kt) * std::exp(-kt * 7.0)); };
            b += (kickAt(0.0) + kickAt(1.5) * 0.8f + kickAt(2.75) * 0.7f) * 0.7f;
            auto snareAt = [&](double beatTime) { double kt = (inBar - beatTime) * spb; if (kt < 0 || kt > 0.4) return 0.f; return (float)((frand(S.rng) * 0.6f + std::sin(TAU * 185.0 * kt) * 0.4f) * std::exp(-kt * 16.0)); };
            b += (snareAt(1.0) + snareAt(3.0)) * 0.55f;
            if (st >= 0 && st < 0.06) { float h = frand(S.rng); float acc = (si % 4 == 2) ? 0.6f : 0.35f; b += h * (float)std::exp(-st * 70.0) * acc * 0.35f * ((si % 2) ? 0.7f : 1.f); }
            // rhodes-ish chord stabs with tremolo, on beat 1 and the "and" of 3
            float pad = 0;
            for (int q = 0; q < 2; q++) {
                double ct = (inBar - (q == 0 ? 0.0 : 2.5)) * spb; if (ct < 0) continue;
                float e = (float)(std::min(1.0, ct * 60.0) * std::exp(-ct * (q == 0 ? 0.9 : 1.6)));
                for (int k = 0; k < 4; k++) { float f = chords[chord][k] * (1.f + 0.0025f * std::sin((float)(TAU * 0.4 * S.t + k))); pad += (std::sin((float)(TAU * f * S.t)) + 0.25f * std::sin((float)(TAU * f * 2.0 * S.t))) * e * 0.06f; }
            }
            pad *= 0.85f + 0.15f * std::sin((float)(TAU * 4.5 * S.t));
            // bass
            double bt2 = std::fmod(inBar, 2.0) * spb; float bass = std::sin((float)(TAU * bassN[chord] * S.t)) * (float)(std::min(1.0, bt2 * 80.0) * std::exp(-bt2 * 2.0)) * 0.32f;
            // vinyl crackle
            float cr = 0; if ((S.rng & 2047u) == 7u) S.crackle = 1.f; S.crackle *= 0.97f; cr = frand(S.rng) * S.crackle * 0.12f + frand(S.rng) * 0.006f;
            float mix = b + pad + bass + cr;
            S.beatLP += (mix - S.beatLP) * 0.22f; // lo-fi low-pass
            L += S.beatLP * 0.42f; R += S.beatLP * 0.42f;
            S.beatT += dt;
        }
        // short room echo for character
        int rp = (S.dpos + 22050 - 7000) % 22050;
        float eL = S.delayL[rp], eR = S.delayR[(S.dpos + 22050 - 8100) % 22050];
        S.delayL[S.dpos] = L * 0.5f + eR * 0.25f; S.delayR[S.dpos] = R * 0.5f + eL * 0.25f; S.dpos = (S.dpos + 1) % 22050;
        L += eL * 0.18f; R += eR * 0.18f;
        L *= A.master; R *= A.master;
        L = std::tanh(L); R = std::tanh(R);
        out[i * 2] = L; out[i * 2 + 1] = R;
        S.t += dt;
    }
}

static void initAudio() {
    SDL_AudioSpec want, have; SDL_zero(want);
    want.freq = AUDIO_RATE; want.format = AUDIO_F32SYS; want.channels = 2; want.samples = 1024; want.callback = audioCallback;
    g_audioDev = SDL_OpenAudioDevice(nullptr, 0, &want, &have, 0);
    if (!g_audioDev) { fprintf(stderr, "Audio unavailable: %s\n", SDL_GetError()); return; }
    for (auto& v : g_au.voices) v.alive = false;
    SDL_PauseAudioDevice(g_audioDev, 0);
}
static void sfx(int id, float vol, float pitch, const V3* pos) {
    if ((!g_audioDev && !g_audioOffline) || id < 0 || id >= SFX_COUNT) return;
    float pan = 0;
    if (pos) {
        V3 d = *pos - g_camPos; float dist = len(d);
        vol *= 1.f / (1.f + dist * dist * 0.004f);
        if (vol < 0.02f) return;
        pan = clampf(dot(norm(d), g_camRight) * 0.8f, -0.8f, 0.8f);
    }
    if (g_audioDev) SDL_LockAudioDevice(g_audioDev);
    int slot = -1; float oldest = -1;
    for (int k = 0; k < 48; k++) { if (!g_au.voices[k].alive) { slot = k; break; } if (g_au.voices[k].t > oldest) { oldest = g_au.voices[k].t; slot = k; } }
    Voice& v = g_au.voices[slot];
    v.id = id; v.t = 0; v.vol = vol; v.pitch = pitch * (1.f + g_rng.r(-0.03f, 0.03f)); v.pan = pan; v.dur = SFX_DUR[id]; v.seed = g_rng.u() | 1u; v.s1 = v.s2 = v.s3 = 0; v.alive = true;
    if (g_audioDev) SDL_UnlockAudioDevice(g_audioDev);
}
static void setAudioLoops(float roll, float rough, float grind, bool metal, float slide, float wind, float waves, bool beat, float master) {
    if (!g_audioDev && !g_audioOffline) return;
    if (g_audioDev) SDL_LockAudioDevice(g_audioDev);
    g_au.roll = roll; g_au.rollRough = rough; g_au.grind = grind; g_au.grindMetal = metal ? 1.f : 0.f; g_au.slide = slide; g_au.wind = wind; g_au.waves = waves; g_au.beat = beat; g_au.master = master;
    if (g_audioDev) SDL_UnlockAudioDevice(g_audioDev);
}

// ---------------------------------------------------------------------------
//  HUD (pixel-font quads)
// ---------------------------------------------------------------------------
struct Hud {
    Mesh m; float W = 1600, H = 900;
    void rect(float x, float y, float w, float h, V4 c) {
        V3 n(0, 0, 1);
        m.vert(V3(x, y, 0), n, c, V2(), 0); m.vert(V3(x + w, y, 0), n, c, V2(), 0); m.vert(V3(x + w, y + h, 0), n, c, V2(), 0);
        m.vert(V3(x, y, 0), n, c, V2(), 0); m.vert(V3(x + w, y + h, 0), n, c, V2(), 0); m.vert(V3(x, y + h, 0), n, c, V2(), 0);
    }
    void tri(V2 a, V2 b, V2 c, V4 col) { V3 n(0, 0, 1); m.vert(V3(a.x, a.y, 0), n, col, V2(), 0); m.vert(V3(b.x, b.y, 0), n, col, V2(), 0); m.vert(V3(c.x, c.y, 0), n, col, V2(), 0); }
    void frame(float x, float y, float w, float h, float t, V4 c) { rect(x, y, w, t, c); rect(x, y + h - t, w, t, c); rect(x, y, t, h, c); rect(x + w - t, y, t, h, c); }
    static float textW(const std::string& s, float sc) { return s.empty() ? 0.f : (float)s.size() * 6.f * sc - sc; }
    void text(float x, float y, const std::string& s, float sc, V4 c, bool shadow = true) {
        if (shadow) { V4 sh(0, 0, 0, c.w * 0.55f); textRaw(x + sc * 0.6f + 1, y + sc * 0.6f + 1, s, sc, sh); }
        textRaw(x, y, s, sc, c);
    }
    void textRaw(float x, float y, const std::string& s, float sc, V4 c) {
        float cx = x;
        for (char ch0 : s) {
            unsigned char ch = (unsigned char)ch0; if (ch >= 128) ch = '?';
            for (int r = 0; r < 7; r++) { uint8_t bits = g_font[ch][r]; if (!bits) continue;
                for (int q = 0; q < 5; q++) if (bits & (1 << (4 - q))) {
                    int run = 1; while (q + run < 5 && (bits & (1 << (4 - q - run)))) run++;
                    rect(cx + q * sc, y + r * sc, sc * run, sc, c); q += run - 1;
                } }
            cx += 6 * sc;
        }
    }
    void textC(float cx, float y, const std::string& s, float sc, V4 c, bool shadow = true) { text(cx - textW(s, sc) * 0.5f, y, s, sc, c, shadow); }
    void textR(float rx, float y, const std::string& s, float sc, V4 c, bool shadow = true) { text(rx - textW(s, sc), y, s, sc, c, shadow); }
};
static Hud g_hud;
static std::string commas(long long v) {
    bool neg = v < 0; if (neg) v = -v; std::string s = std::to_string(v), o; int c = 0;
    for (int i = (int)s.size() - 1; i >= 0; i--) { o.insert(o.begin(), s[i]); if (++c % 3 == 0 && i > 0) o.insert(o.begin(), ','); }
    return neg ? "-" + o : o;
}

// ---------------------------------------------------------------------------
//  Replay system: ring buffer of skater pose + world render state
// ---------------------------------------------------------------------------
struct BotRS { V3 pos; float yaw, tip; int state; };
struct RFrame { SkPose pose; std::vector<VehRS> veh; std::vector<PedRS> peds; std::vector<BotRS> bots; float speed = 0; };
static const int REPLAY_CAP = 120 * 12;
static std::vector<RFrame> g_ring;
struct ReplayState {
    bool active = false; double t = 0; long long s = 0, e = 0, apex = 0; float hold = 0; float realT = 0;
    V3 camPos, side, dir; bool camInit = false; std::string label; int pts = 0; bool bail = false;
    std::vector<Bot> savedBots; float rate = 1;
};
static ReplayState g_rp;

static void snapshotRS() {
    g_vehRS.resize(g_veh.size());
    for (size_t i = 0; i < g_veh.size(); i++) { const Vehicle& v = g_veh[i]; g_vehRS[i] = {v.pos, v.yaw, v.pitch, v.caution, v.lidar, v.brake, v.type}; }
    g_pedRS.resize(g_peds.size());
    for (size_t i = 0; i < g_peds.size(); i++) { const Ped& p = g_peds[i]; g_pedRS[i] = {p.pos, p.yaw, p.phase, p.fall, p.state, p.stateT, p.knockDir}; }
}
static void recordFrame() {
    if (g_ring.empty()) g_ring.resize(REPLAY_CAP);
    RFrame& f = g_ring[(size_t)(g_frame % REPLAY_CAP)];
    f.pose = S.pose; f.veh = g_vehRS; f.peds = g_pedRS; f.speed = g_sk.speed;
    f.bots.resize(g_bots.size());
    for (size_t i = 0; i < g_bots.size(); i++) f.bots[i] = {g_bots[i].pos, g_bots[i].yaw, g_bots[i].tip, g_bots[i].state};
}
static SkPose lerpPose(const SkPose& a, const SkPose& b, float t) {
    SkPose p = (t < 0.5f) ? a : b;
    if (a.bail != b.bail) return p;
    p.pos = lerp3(a.pos, b.pos, t); p.L = norm(lerp3(a.L, b.L, t)); p.U = norm(lerp3(a.U, b.U, t));
    p.boardQ = qslerp(a.boardQ, b.boardQ, t); p.boardPos = lerp3(a.boardPos, b.boardPos, t);
    p.baseQ = qslerp(a.baseQ, b.baseQ, t); p.basePos = lerp3(a.basePos, b.basePos, t);
    p.crouch = lerpf(a.crouch, b.crouch, t); p.lean = lerpf(a.lean, b.lean, t); p.brake = lerpf(a.brake, b.brake, t); p.slide = lerpf(a.slide, b.slide, t);
    p.manualAmt = lerpf(a.manualAmt, b.manualAmt, t); p.grabBlend = lerpf(a.grabBlend, b.grabBlend, t); p.flipLift = lerpf(a.flipLift, b.flipLift, t);
    p.armsUp = lerpf(a.armsUp, b.armsUp, t); p.squash = lerpf(a.squash, b.squash, t); p.balance = lerpf(a.balance, b.balance, t); p.wheelRot = lerpf(a.wheelRot, b.wheelRot, t);
    if (a.pushPh >= 0 && b.pushPh >= 0 && b.pushPh >= a.pushPh) p.pushPh = lerpf(a.pushPh, b.pushPh, t);
    if (a.bail) { for (int i = 0; i < RJ_N; i++) p.rag[i] = lerp3(a.rag[i], b.rag[i], t); p.bailBoardQ = qslerp(a.bailBoardQ, b.bailBoardQ, t); p.bailBoardPos = lerp3(a.bailBoardPos, b.bailBoardPos, t); p.pos = lerp3(a.pos, b.pos, t); }
    return p;
}
static bool camSpotFree(const V3& p) {
    if (outOfBounds(p.x, p.z) && p.z > SEAWALL_Z) return false;
    float gh = groundAt(p.x, p.z, p.y + 40.f).h; return gh < p.y - 0.15f;
}
static bool startReplay() {
    long long newest = g_frame - 1, oldest = std::max(0LL, g_frame - REPLAY_CAP + 2);
    if (g_lastTrick.endF < 0 || g_ring.empty()) { popup("NO TRICK TO REPLAY YET", hexc(0xff9d5c)); return false; }
    long long e = std::min(g_lastTrick.endF + 100, newest);
    long long s = std::max(g_lastTrick.startF, std::max(oldest, e - 620));
    if (e - s < 40) { popup("REPLAY EXPIRED - LAND A NEW TRICK", hexc(0xff9d5c)); return false; }
    g_rp.active = true; g_rp.s = s; g_rp.e = e; g_rp.apex = std::min(std::max(g_lastTrick.apexF, s), e); g_rp.t = (double)s; g_rp.hold = 0; g_rp.realT = 0;
    g_rp.label = g_lastTrick.label; g_rp.pts = g_lastTrick.pts; g_rp.bail = g_lastTrick.bail; g_rp.camInit = false;
    g_rp.savedBots = g_bots;
    // camera rail: filmer runs alongside the line, low and close
    V3 p0 = g_ring[(size_t)(s % REPLAY_CAP)].pose.pos, p1 = g_ring[(size_t)(e % REPLAY_CAP)].pose.pos, pa = g_ring[(size_t)(g_rp.apex % REPLAY_CAP)].pose.pos;
    V3 d = flat(p1 - p0); if (len(d) < 1.f) d = flat(g_ring[(size_t)(g_rp.apex % REPLAY_CAP)].pose.L);
    g_rp.dir = norm(d); V3 side = cross(g_rp.dir, V3(0, 1, 0));
    int good[2] = {0, 0};
    for (int k = 0; k < 2; k++) { V3 sd = side * (k ? -1.f : 1.f); for (int q = 1; q <= 6; q++) { V3 c = pa + sd * (0.6f * q); c.y = groundAt(c.x, c.z, pa.y + 1.f).h + 0.35f; if (camSpotFree(c)) good[k]++; } }
    g_rp.side = side * (good[1] > good[0] ? -1.f : 1.f);
    sfx(SFX_SHUTTER, 0.8f, 1.f);
    return true;
}
static void endReplay() {
    if (!g_rp.active) return;
    g_rp.active = false; g_bots = g_rp.savedBots; snapshotRS(); sfx(SFX_CLICK, 0.6f, 1.f);
}

// ---------------------------------------------------------------------------
//  Camera
// ---------------------------------------------------------------------------
enum { CAM_CHASE = 0, CAM_HIGH, CAM_FILMER };
static const char* CAM_NAMES[3] = {"CHASE CAM", "HIGH CAM", "FILMER CAM"};
struct CamState { int mode = 0; V3 pos, look; float yaw = -PI / 2, fov = 65.f; bool init = false; float labelT = 0; };
static CamState g_cam;

static V3 camCollide(const V3& focus, const V3& want) {
    V3 d = want - focus; float L = len(d); if (L < 1e-3f) return want; V3 u = d / L;
    float ok = 0;
    for (float s = 0.3f; s <= L; s += 0.2f) { V3 p = focus + u * s; if (!camSpotFree(p) && p.z > SEAWALL_Z - 0.5f) break; ok = s; }
    if (ok + 0.25f >= L) ok = L;
    V3 r = focus + u * std::max(0.6f, ok - 0.15f);
    float gh = groundAt(r.x, r.z, r.y + 0.5f).h; if (r.z > SEAWALL_Z && r.y < gh + 0.3f) r.y = gh + 0.3f;
    return r;
}
static void updateCamera(float dt) {
    V3 focus = (S.st == ST_BAIL) ? S.rag.p[RJ_PELVIS] : S.pos + V3(0, 1.0f, 0);
    V3 v = g_sk.vel; float spd = hlen(v);
    float targetYaw = g_cam.yaw;
    if (S.st == ST_GROUND || S.st == ST_GRIND) { if (spd > 1.2f) targetYaw = std::atan2(v.z, v.x); else targetYaw = S.heading; }
    else if (S.st == ST_AIR) { if (spd > 2.5f && !S.vertAir) targetYaw = std::atan2(v.z, v.x); }
    float rate = (S.st == ST_AIR) ? 1.5f : 4.5f;
    if (!g_cam.init) { g_cam.yaw = targetYaw; }
    g_cam.yaw += wrapAngle(targetYaw - g_cam.yaw) * (1.f - std::exp(-rate * dt));
    V3 dir(std::cos(g_cam.yaw), 0, std::sin(g_cam.yaw)), side = cross(dir, V3(0, 1, 0));
    V3 want, look; float fov;
    float sp = g_sk.speed;
    if (g_cam.mode == CAM_CHASE) {
        float dist = 4.4f + std::min(sp, 18.f) * 0.07f;
        want = focus - dir * dist + V3(0, 1.25f, 0); look = focus + dir * 2.0f + V3(0, -0.15f, 0);
        fov = 64.f + clampf(sp - 5.f, 0.f, 15.f) * 1.15f;
    } else if (g_cam.mode == CAM_HIGH) {
        want = focus - dir * 8.5f + V3(0, 5.5f, 0); look = focus + dir * 2.5f; fov = 56.f + clampf(sp - 5.f, 0.f, 15.f) * 0.6f;
    } else {
        want = focus + side * 2.6f + dir * 2.2f + V3(0, -0.35f, 0); look = focus + dir * 0.6f - V3(0, 0.25f, 0); fov = 92.f;
    }
    V3 cpos = camCollide(focus, want);
    if (!g_cam.init) { g_cam.pos = cpos; g_cam.look = look; g_cam.fov = fov; g_cam.init = true; }
    float pr = (g_cam.mode == CAM_FILMER) ? 5.f : 9.f;
    g_cam.pos = lerp3(g_cam.pos, cpos, 1.f - std::exp(-pr * dt));
    if (len(g_cam.pos - focus) > 14.f) g_cam.pos = cpos;
    g_cam.look = lerp3(g_cam.look, look, 1.f - std::exp(-12.f * dt));
    g_cam.fov = lerpf(g_cam.fov, fov, 1.f - std::exp(-3.f * dt));
}
static void replayCamera(const SkPose& P, float dt, V3& pos, V3& look, float& fov) {
    V3 sk = P.bail ? P.rag[RJ_PELVIS] : P.pos;
    V3 want = sk + g_rp.side * 2.7f + g_rp.dir * 1.1f;
    want.y = groundAt(want.x, want.z, std::max(sk.y, want.y) + 0.8f).h + 0.32f;
    if (!camSpotFree(want)) { want = sk + g_rp.side * 1.4f + g_rp.dir * 0.6f; want.y = groundAt(want.x, want.z, sk.y + 0.8f).h + 0.32f; }
    if (!g_rp.camInit) { g_rp.camPos = want; g_rp.camInit = true; }
    g_rp.camPos = lerp3(g_rp.camPos, want, 1.f - std::exp(-4.f * dt));
    pos = g_rp.camPos; look = sk + V3(0, 0.75f, 0); fov = 100.f;
}

// ---------------------------------------------------------------------------
//  HUD drawing
// ---------------------------------------------------------------------------
static bool g_showHelp = false; static float g_titleT = 7.f; static bool g_beatOn = true;
static void hudProject(const M4& VP, const V3& p, float& sx, float& sy, bool& ok) {
    V4 c = m4v4(VP, V4(p.x, p.y, p.z, 1)); ok = c.w > 0.1f; if (!ok) return;
    sx = (c.x / c.w * 0.5f + 0.5f) * g_hud.W; sy = (1.f - (c.y / c.w * 0.5f + 0.5f)) * g_hud.H;
    ok = sx > -200 && sx < g_hud.W + 200 && sy > -100 && sy < g_hud.H + 100;
}
static std::vector<std::array<float, 4>> g_bubbleRects;
static void drawBubble(const M4& VP, const V3& wp, const std::string& text, float alpha) {
    float sx, sy; bool ok; hudProject(VP, wp, sx, sy, ok); if (!ok) return;
    float dist = len(wp - g_camPos); if (dist > 38.f) return;
    float sc = clampf(3.2f - dist / 12.f, 1.5f, 3.f);
    float w = Hud::textW(text, sc) + sc * 8, h = 7 * sc + sc * 7;
    float x = sx - w * 0.5f, y = sy - h - sc * 5;
    for (int it = 0; it < 6; it++) {
        bool hit = false;
        for (auto& r : g_bubbleRects) if (x < r[0] + r[2] + 4 && x + w + 4 > r[0] && y < r[1] + r[3] + 4 && y + h + 4 > r[1]) { y = r[1] - h - 6; hit = true; }
        if (!hit) break;
    }
    g_bubbleRects.push_back({x, y, w, h});
    V4 bg(1, 1, 1, 0.92f * alpha), fg(0.1f, 0.1f, 0.12f, alpha);
    g_hud.rect(x + sc, y + sc, w, h, V4(0, 0, 0, 0.25f * alpha));
    g_hud.rect(x, y, w, h, bg);
    g_hud.tri(V2(sx - sc * 3, y + h), V2(sx + sc * 3, y + h), V2(sx - sc * 1, y + h + sc * 5), bg);
    g_hud.text(x + sc * 4, y + sc * 3.5f, text, sc, fg, false);
}
static void drawHUD(const M4& VP, float fps) {
    Hud& h = g_hud; float W = h.W, H = h.H; float u = std::max(1.f, std::floor(H / 300.f));  // base pixel scale
    V4 white(1, 1, 1, 1), yel = hexc(0xffd23f), cyan = hexc(0x5ce1e6), dim(1, 1, 1, 0.65f), panel(0.04f, 0.05f, 0.08f, 0.55f);
    if (g_rp.active) {
        // 4:3 viewfinder
        float vw = std::min(W, H * 4.f / 3.f), x0 = (W - vw) * 0.5f, x1 = x0 + vw; float m = u * 10;
        V4 vf(1, 1, 1, 0.85f);
        float bl = u * 14, bt = std::max(1.f, u * 0.8f);
        h.rect(x0 + m, H * 0.0f + m, bl, bt, vf); h.rect(x0 + m, m, bt, bl, vf);
        h.rect(x1 - m - bl, m, bl, bt, vf); h.rect(x1 - m - bt, m, bt, bl, vf);
        h.rect(x0 + m, H - m - bt, bl, bt, vf); h.rect(x0 + m, H - m - bl, bt, bl, vf);
        h.rect(x1 - m - bl, H - m - bt, bl, bt, vf); h.rect(x1 - m - bt, H - m - bl, bt, bl, vf);
        float cx = W * 0.5f, cy = H * 0.5f; h.rect(cx - u * 5, cy - bt * 0.5f, u * 10, bt, V4(1, 1, 1, 0.4f)); h.rect(cx - bt * 0.5f, cy - u * 5, bt, u * 10, V4(1, 1, 1, 0.4f));
        bool blink = std::fmod(g_rp.realT, 1.f) < 0.6f;
        if (blink) { h.rect(x0 + m * 2.5f, m * 2.5f, u * 5, u * 5, hexc(0xff2a2a)); }
        h.text(x0 + m * 2.5f + u * 8, m * 2.5f - u * 0.5f, "REC", u * 1.2f, white);
        h.textR(x1 - m * 2.5f, m * 2.5f - u * 0.5f, "SP  VX-1000", u * 1.0f, white);
        // battery
        float bx = x1 - m * 2.5f - u * 22, by = m * 2.5f + u * 11; h.frame(bx, by, u * 18, u * 7, std::max(1.f, u * 0.6f), white); h.rect(bx + u * 18, by + u * 2, u * 1.5f, u * 3, white);
        for (int k = 0; k < 3; k++) h.rect(bx + u * (1.5f + k * 5.5f), by + u * 1.5f, u * 4.5f, u * 4, white);
        // timestamp
        time_t now = time(nullptr); struct tm* lt = localtime(&now);
        static const char* MON[] = {"JAN", "FEB", "MAR", "APR", "MAY", "JUN", "JUL", "AUG", "SEP", "OCT", "NOV", "DEC"};
        char buf[64];
        if (lt) {
            int hr = lt->tm_hour % 12; if (hr == 0) hr = 12;
            snprintf(buf, sizeof buf, "%s %02d %04d", MON[lt->tm_mon], lt->tm_mday, lt->tm_year + 1900); h.text(x0 + m * 2.5f, H - m * 2.5f - u * 22, buf, u * 1.4f, white);
            snprintf(buf, sizeof buf, "%d:%02d:%02d %s", hr, lt->tm_min, lt->tm_sec, lt->tm_hour >= 12 ? "PM" : "AM"); h.text(x0 + m * 2.5f, H - m * 2.5f - u * 10, buf, u * 1.4f, white);
        }
        double secs = (g_rp.t - g_rp.s) / 120.0; int fr = (int)(std::fmod(secs, 1.0) * 30.0);
        snprintf(buf, sizeof buf, "0:00:%02d:%02d", (int)secs, fr); h.textR(x1 - m * 2.5f, H - m * 2.5f - u * 10, buf, u * 1.4f, white);
        h.textR(x1 - m * 2.5f, H - m * 2.5f - u * 22, g_rp.rate < 0.6f ? "SLOW >" : "PLAY >", u * 1.4f, white);
        std::string cap = g_rp.label; if (g_rp.pts > 0) cap += "   " + commas(g_rp.pts);
        float csc = u * 1.6f; while (Hud::textW(cap, csc) > vw * 0.8f && csc > u * 0.8f) csc -= u * 0.2f;
        h.textC(W * 0.5f, H - m * 2.5f - u * 40, cap, csc, g_rp.bail ? hexc(0xff7070) : yel);
        h.textC(W * 0.5f, m * 2.5f + u * 2, "INSTANT REPLAY  -  Z / ESC TO EXIT", u * 1.0f, dim);
        return;
    }
    // speech bubbles
    g_bubbleRects.clear();
    for (auto& p : g_peds) if (p.bubbleT > 0 && !p.bubble.empty()) drawBubble(VP, p.pos + V3(0, 2.05f * p.height, 0), p.bubble, std::min(1.f, p.bubbleT * 3.f));
    for (auto& b : g_bots) if (b.bubbleT > 0 && !b.bubble.empty()) drawBubble(VP, b.pos + V3(0, 1.0f, 0), b.bubble, std::min(1.f, b.bubbleT * 3.f));
    float m = u * 6;
    // score block
    std::string scs = commas(g_score); float bxo = std::max(u * 62, Hud::textW(scs, u * 2.4f) + u * 12);
    long long best = g_mode == 1 ? g_bestSession : g_best;
    std::string bc = "BEST COMBO " + commas(g_bestCombo);
    float pw = bxo + std::max(u * 44, Hud::textW(bc, u * 0.9f)) + u * 6;
    h.rect(m, m, pw, u * 33, panel);
    h.text(m + u * 4, m + u * 4, "SCORE", u * 1.2f, dim);
    h.text(m + u * 4, m + u * 13, scs, u * 2.4f, white);
    h.text(m + bxo, m + u * 4, std::string(g_mode == 1 ? "SESSION BEST" : "BEST"), u * 1.0f, dim);
    h.text(m + bxo, m + u * 13, commas(best), u * 1.4f, yel);
    h.text(m + bxo, m + u * 23, bc, u * 0.9f, dim);
    // mode / timer
    if (g_mode == 1) {
        int t = (int)std::ceil(std::max(0.f, g_sessionT)); char buf[32]; snprintf(buf, sizeof buf, "%d:%02d", t / 60, t % 60);
        V4 tc = g_sessionT < 10 ? (std::fmod(g_sessionT, 0.5f) < 0.25f ? hexc(0xff4d4d) : white) : white;
        h.rect(W * 0.5f - u * 30, m, u * 60, u * 22, panel);
        h.textC(W * 0.5f, m + u * 3, "2-MIN SESSION", u * 0.9f, dim);
        h.textC(W * 0.5f, m + u * 10, buf, u * 1.8f, tc);
    } else {
        h.textC(W * 0.5f, m + u * 2, "FREE SKATE", u * 1.0f, dim);
        h.textC(W * 0.5f, m + u * 10, "ENTER: START 2-MIN SESSION   H: CONTROLS", u * 0.8f, V4(1, 1, 1, 0.45f));
    }
    // S-K-A-T-E
    const char* sk = "SKATE"; float bs = u * 11, bx0 = W - m - 5 * (bs + u * 2);
    for (int i = 0; i < 5; i++) {
        bool got = false; for (auto& L : g_letters) if (L.c == sk[i] && L.got) got = true;
        float x = bx0 + i * (bs + u * 2);
        h.rect(x, m, bs, bs, got ? yel : panel); h.frame(x, m, bs, bs, std::max(1.f, u * 0.5f), got ? yel : V4(1, 1, 1, 0.35f));
        h.textC(x + bs * 0.5f + u * 0.3f, m + (bs - 7 * u * 1.1f) * 0.5f, std::string(1, sk[i]), u * 1.1f, got ? hexc(0x1b1b1b) : V4(1, 1, 1, 0.5f), false);
    }
    // speedometer
    float mph = g_sk.speed * 2.237f;
    { float x = W - m - u * 70, y = H - m - u * 30; h.rect(x, y, u * 70, u * 30, panel);
      h.textR(x + u * 46, y + u * 5, std::to_string((int)(mph + 0.5f)), u * 2.6f, white); h.text(x + u * 50, y + u * 12, "MPH", u * 1.0f, dim);
      int segs = 14; for (int k = 0; k < segs; k++) { float f = (k + 1) / (float)segs; bool on = mph / 40.f >= f - 0.5f / segs;
        V4 c = on ? mixc(cyan, hexc(0xff4d6d), f) : V4(1, 1, 1, 0.12f); h.rect(x + u * 4 + k * u * 4.5f, y + u * 24, u * 3.5f, u * 3, c); } }
    // camera label
    if (g_cam.labelT > 0) h.textC(W * 0.5f, H - m - u * 12, CAM_NAMES[g_cam.mode], u * 1.2f, V4(1, 1, 1, std::min(1.f, g_cam.labelT)));
    // combo
    if (!g_combo.list.empty()) {
        std::vector<std::string> lines; std::string cur; float maxW = W * 0.6f; float sc = u * 1.25f;
        for (size_t i = 0; i < g_combo.list.size(); i++) {
            std::string part = (i ? " + " : "") + g_combo.list[i].name;
            if (Hud::textW(cur + part, sc) > maxW && !cur.empty()) { lines.push_back(cur); cur = g_combo.list[i].name; } else cur += part;
        }
        if (!cur.empty()) lines.push_back(cur);
        if (lines.size() > 3) lines.erase(lines.begin(), lines.end() - 3);
        float y = H * 0.70f;
        for (auto& l : lines) { h.textC(W * 0.5f, y, l, sc, white); y += sc * 9; }
        std::string tot = commas((long long)g_combo.base()) + "  X  " + std::to_string(g_combo.mult());
        h.textC(W * 0.5f, y + u * 2, tot, u * 2.0f, yel);
    }
    // balance meters
    if (S.st == ST_GRIND || S.manual) {
        bool grind = S.st == ST_GRIND;
        if (grind) {
            float bw = u * 110, x = W * 0.5f - bw * 0.5f, y = H * 0.60f;
            h.rect(x, y, bw, u * 5, panel); h.rect(x + bw * 0.5f - u * 9, y, u * 18, u * 5, V4(0.3f, 0.9f, 0.5f, 0.35f));
            float nx = x + bw * 0.5f + clampf(S.bal, -1, 1) * bw * 0.5f; V4 nc = std::fabs(S.bal) > 0.7f ? hexc(0xff4d4d) : yel;
            h.rect(nx - u * 1.2f, y - u * 2, u * 2.4f, u * 9, nc);
            h.textC(W * 0.5f, y - u * 10, "A / D  BALANCE", u * 0.9f, dim);
        } else {
            float bh = u * 70, x = W * 0.5f + u * 40, y = H * 0.45f - bh * 0.5f;
            h.rect(x, y, u * 5, bh, panel); h.rect(x, y + bh * 0.5f - u * 7, u * 5, u * 14, V4(0.3f, 0.9f, 0.5f, 0.35f));
            float ny = y + bh * 0.5f - clampf(S.bal, -1, 1) * bh * 0.5f; V4 nc = std::fabs(S.bal) > 0.7f ? hexc(0xff4d4d) : yel;
            h.rect(x - u * 2, ny - u * 1.2f, u * 9, u * 2.4f, nc);
            h.text(x + u * 8, y + bh * 0.5f - u * 3, "W / S", u * 0.9f, dim);
        }
    }
    if (S.charging && S.st != ST_BAIL) {
        float bw = u * 40, x = W * 0.5f - bw * 0.5f, y = H * 0.80f + u * 14;
        h.rect(x, y, bw, u * 3, panel); h.rect(x, y, bw * S.charge, u * 3, mixc(cyan, yel, S.charge));
    }
    // popups
    {
        float y = H * 0.33f;
        for (int i = (int)g_popups.size() - 1; i >= 0; i--) {
            const Popup& p = g_popups[i]; float a = std::min(1.f, p.t * 2.f); float rise = (p.big ? 2.6f : 1.8f) - p.t;
            float sc = u * (p.big == 2 ? 3.0f : p.big == 1 ? 2.0f : 1.4f) * (1.f + 0.25f * std::exp(-rise * 10.f));
            V4 c = p.col; c.w = a; h.textC(W * 0.5f, y - rise * u * 4, p.text, sc, c); y += sc * 9;
        }
    }
    // session over
    if (g_sessionOver) {
        float pw = u * 170, ph = u * 70, x = (W - pw) * 0.5f, y = H * 0.32f;
        h.rect(x, y, pw, ph, V4(0.03f, 0.04f, 0.07f, 0.82f)); h.frame(x, y, pw, ph, u, yel);
        h.textC(W * 0.5f, y + u * 6, "SESSION OVER", u * 2.6f, yel);
        h.textC(W * 0.5f, y + u * 28, "SCORE  " + commas(g_score), u * 1.8f, white);
        h.textC(W * 0.5f, y + u * 44, "SESSION BEST  " + commas(g_bestSession), u * 1.2f, dim);
        h.textC(W * 0.5f, y + u * 57, "ENTER: GO AGAIN    F: FREE SKATE", u * 1.0f, cyan);
    }
    // title card
    if (g_titleT > 0 && !g_showHelp && g_popups.empty() && g_combo.list.empty()) {
        float a = std::min(1.f, g_titleT / 1.5f);
        h.textC(W * 0.5f, H * 0.14f, "SF STREET SESSION '26", u * 3.6f, V4(1, 1, 1, a));
        h.textC(W * 0.5f, H * 0.14f + u * 30, "EMBARCADERO  -  NOB HILL BOMB  -  KARL THE FOG", u * 1.1f, V4(1, 0.85f, 0.4f, a));
        h.textC(W * 0.5f, H * 0.14f + u * 42, "PRESS H FOR CONTROLS", u * 1.1f, V4(1, 1, 1, a * 0.8f));
    }
    // controls overlay
    if (g_showHelp) {
        static const char* lines[] = {
            "W / UP ........ PUSH          S / DOWN .... BRAKE (FOOT DRAG)",
            "A D / ARROWS .. STEER / SPIN  SHIFT ....... POWERSLIDE",
            "SPACE (HOLD) .. CROUCH, RELEASE TO OLLIE (HOLD LONGER = HIGHER)",
            "J ............. FLIP: KICKFLIP | +A HEEL | +D SHOVE-IT | +W 360 | +S IMPOSSIBLE",
            "              PRESS J AGAIN MID-FLIP FOR A DOUBLE",
            "K (HOLD) ...... GRAB: INDY | +A MELON | +D STALEFISH | +W NOSE | +S TAIL",
            "L NEAR A RAIL . GRIND: 50-50 | +W NOSEGRIND | +S 5-0 | +A BOARDSLIDE",
            "              +D SMITH | W+A/W+D CROOKED.  A/D KEEPS BALANCE",
            "M / N ......... MANUAL / NOSE MANUAL (W/S BALANCE, LINK COMBOS)",
            "C ............. CAMERA: CHASE / HIGH / FILMER",
            "Z ............. INSTANT REPLAY OF YOUR LAST TRICK (VX FISHEYE)",
            "ENTER ......... 2-MINUTE SESSION     B ... TOGGLE LO-FI BEAT",
            "R ............. RESPAWN    1-5 ... SPOTS    H/F1 ... THIS HELP    ESC ... QUIT",
            "",
            "TIPS: RIDE ROBOTAXI ROOFS (LIDAR SURF), HOP CARS & CABLE CAR TRACKS,",
            "BUST HYDRANTS FOR A GEYSER BOOST, HIPPIE-JUMP DELIVERY BOTS, FIND S-K-A-T-E.",
        };
        int n = (int)(sizeof(lines) / sizeof(lines[0])); float sc = u * 1.05f;
        float pw = 0; for (int i = 0; i < n; i++) pw = std::max(pw, Hud::textW(lines[i], sc));
        pw += u * 16; float ph = n * sc * 10 + u * 26; float x = (W - pw) * 0.5f, y = (H - ph) * 0.5f;
        h.rect(x, y, pw, ph, V4(0.02f, 0.03f, 0.06f, 0.86f)); h.frame(x, y, pw, ph, std::max(1.f, u * 0.6f), cyan);
        h.textC(W * 0.5f, y + u * 5, "CONTROLS", u * 1.8f, yel);
        for (int i = 0; i < n; i++) h.text(x + u * 8, y + u * 22 + i * sc * 10, lines[i], sc, i >= n - 2 ? cyan : white);
    }
    (void)fps;
}

// ---------------------------------------------------------------------------
//  Water surface grid
// ---------------------------------------------------------------------------
static void buildWaterMesh(Mesh& M) {
    const int NX = 140, NZ = 90; std::vector<V3> pts((NX + 1) * (NZ + 1));
    for (int j = 0; j <= NZ; j++) for (int i = 0; i <= NX; i++) {
        float s = i / (float)NX * 2.f - 1.f, t = j / (float)NZ;
        float x = 2200.f * signf(s) * std::pow(std::fabs(s), 2.0f), z = -70.5f - 2200.f * std::pow(t, 2.2f);
        pts[j * (NX + 1) + i] = V3(x, WATER_Y, z);
    }
    V4 c(1, 1, 1, 1);
    for (int j = 0; j < NZ; j++) for (int i = 0; i < NX; i++) {
        V3 a = pts[j * (NX + 1) + i], b = pts[j * (NX + 1) + i + 1], cc = pts[(j + 1) * (NX + 1) + i + 1], d = pts[(j + 1) * (NX + 1) + i];
        M.quad(a, b, cc, d, c, 0);
    }
}

// ---------------------------------------------------------------------------
//  Scripted trick showcase (--demo / --record): drives the same inputs a
//  player would press and captions the keys on screen
// ---------------------------------------------------------------------------
struct Keys { bool flipP = false, grabP = false, grindP = false, manualP = false, noseP = false; };
static std::string g_demoKeys, g_demoName; static int g_demoStep = 0, g_demoPh = 0; static float g_demoT = 0, g_demoMark = 0, g_demoLandT = 0;
static bool g_demoSawAir = false, g_demoDone = false, g_demoSawBail = false; static int g_demoStopAfter = 999; static bool g_demoTrace = false;
static void demoCaption(const char* keys, const char* name) { g_demoKeys = keys; g_demoName = name; }
static void demoTeleport(float x, float z, float heading, float speed) {
    V3 dir(std::cos(heading), 0, std::sin(heading)), side(-dir.z, 0, dir.x);
    for (auto& p : g_peds) {
        V3 rel = flat(p.pos - V3(x, 0, z)); float along = dot(rel, dir), across = dot(rel, side);
        if (along > -3.f && along < 26.f && std::fabs(across) < 3.f) { p.pos += side * ((across >= 0 ? 1.f : -1.f) * (3.5f - std::fabs(across))); p.target = p.pos + side * (across >= 0 ? 4.f : -4.f); }
    }
    resetSkaterAt(V3(x, 400.f, z), heading); S.speed = speed; g_cam.init = false; g_demoSawAir = false; g_demoLandT = 0; g_demoSawBail = false;
}
static float demoHeightAboveGround() { return S.pos.y - groundAt(S.pos.x, S.pos.z, S.pos.y - 0.05f).h; }
static void demoNext() { fprintf(stderr, "  [demo] step %d done  score %lld  st %d  pos %.1f %.1f %.1f\n", g_demoStep, g_score, S.st, S.pos.x, S.pos.y, S.pos.z); g_demoStep++; if (g_demoStep > g_demoStopAfter) g_demoDone = true; g_demoPh = 0; g_demoT = 0; g_demoMark = 0; g_demoSawAir = false; g_demoLandT = 0; g_demoSawBail = false; }
static int demoRail(const char* name, int nth) { int k = 0; for (size_t i = 0; i < g_rails.size(); i++) if (g_rails[i].name == name) { if (k == nth) return (int)i; k++; } return -1; }

// returns true while the demo is running
static bool demoDrive(float dt, Input& in, Keys& pend) {
    if (g_demoDone) return false;
    g_demoT += dt;
    if (g_demoTrace) { static int fc = 0; if (++fc % 6 == 0) fprintf(stderr, "t%.2f ph%d st%d pos %.2f %.2f %.2f spd %.2f vel %.1f %.1f %.1f surf %d sa %.2f vert %d grab %d flip %d\n", g_demoT, g_demoPh, S.st, S.pos.x, S.pos.y, S.pos.z, S.speed, S.vel.x, S.vel.y, S.vel.z, S.surf.kind, S.slopeAlong, (int)S.vertAir, S.grab, S.flip); }
    if (S.st == ST_AIR || S.st == ST_GRIND) g_demoSawAir = true;
    if (S.st == ST_BAIL) g_demoSawBail = true;
    if ((g_demoSawAir || g_demoSawBail) && S.st == ST_GROUND) g_demoLandT += dt; else g_demoLandT = 0;
    in = Input();
    // automatic balance assist (what a player does with A/D or W/S)
    auto balance = [&]() {
        if (S.st == ST_GRIND) { in.r = S.bal > 0.04f; in.l = S.bal < -0.04f; }
        else if (S.manual && std::fabs(S.bal) > 0.04f) { float sgn = (S.bal > 0 ? 1.f : -1.f) * (float)S.manualType; in.u = sgn > 0; in.d = sgn < 0; }
    };
    auto landed = [&](float t) { return g_demoLandT > t; };
    float T = g_demoT;
    auto laneKeep = [&]() {
        if (g_demoStep < 1 || g_demoStep > 9 || S.st != ST_GROUND || in.l || in.r) return;
        float desired = -PI / 2 + clampf(-S.pos.x * 0.08f, -0.2f, 0.2f); float e = wrapAngle(desired - S.heading);
        in.r = e > 0.02f; in.l = e < -0.02f;
    };
    // generic "ollie then trick" helper used on the hill
    auto airTrick = [&](const char* keys, const char* name, int flipDir, bool dbl, float charge) {
        // flipDir: -1 = plain ollie, 0 kick, 1 heel(A), 2 shove(D), 3 tre(W), 4 impossible(S)
        if (g_demoPh == 0) { demoCaption(keys, name); g_demoPh = 1; g_demoMark = T; }
        if (g_demoPh == 1) {
            in.space = T - g_demoMark < 0.15f + 0.55f * charge;
            if (!in.space && S.st == ST_GROUND && T - g_demoMark > 0.1f) {}
            if (S.st == ST_AIR) { g_demoPh = 2; g_demoMark = T; }
        }
        if (g_demoPh == 2) {
            if (flipDir < 0) g_demoPh = 4;
            else if (T - g_demoMark > 0.06f) { pend.flipP = true; in.l = flipDir == 1; in.r = flipDir == 2; in.u = flipDir == 3; in.d = flipDir == 4; g_demoPh = dbl ? 3 : 4; }
        } else if (g_demoPh == 3) {
            if (T - g_demoMark > 0.2f) { pend.flipP = true; g_demoPh = 4; }
        } else if (g_demoPh == 4) {
            if (landed(0.55f)) demoNext();
        }
    };
    switch (g_demoStep) {
        case 0: demoCaption("W", "PUSH OFF - TOP OF THE HILL"); if (T < 0.02f) {
                // park the cable car at the top terminal so the hill line is clear
                for (auto& v : g_veh) if (v.type == VT_CABLECAR) { v.u = v.total; v.dir = -1; v.speed = 0; v.stopT = 14.f; }
                demoTeleport(0, 236, -PI / 2, 0); g_cam.mode = CAM_CHASE;
            } in.u = T > 0.4f; if (T > 3.2f) demoNext(); break;
        case 1: airTrick("HOLD SPACE, RELEASE", "OLLIE  (HOLD LONGER = HIGHER)", -1, false, 0.6f); break;
        case 2: airTrick("SPACE + J", "KICKFLIP", 0, false, 0.5f); break;
        case 3: airTrick("SPACE + A + J", "HEELFLIP", 1, false, 0.5f); break;
        case 4: airTrick("SPACE + D + J", "POP SHOVE-IT", 2, false, 0.5f); break;
        case 5: airTrick("SPACE + W + J", "360 FLIP (TRE FLIP)", 3, false, 0.8f); break;
        case 6: airTrick("SPACE + S + J", "IMPOSSIBLE", 4, false, 0.8f); break;
        case 7: airTrick("SPACE (FULL) + J ... J", "DOUBLE KICKFLIP", 0, true, 1.0f); break;
        case 8: { // 180 + grab
            if (g_demoPh == 0) { demoCaption("SPACE, THEN HOLD D + K", "STALEFISH GRAB + FS 180 SPIN"); g_demoPh = 1; g_demoMark = T; }
            if (g_demoPh == 1) { in.space = T - g_demoMark < 0.7f; if (S.st == ST_AIR) { g_demoPh = 2; g_demoMark = T; } }
            if (g_demoPh == 2) {
                float a = T - g_demoMark;
                if (S.st == ST_AIR) { in.r = std::fabs(S.spin) < PI - 0.35f; in.grab = S.vel.y > -3.5f; if (a > 0.05f && a < 0.07f + dt) pend.grabP = true; }
                if (landed(0.6f)) demoNext();
            } } break;
        case 9: demoCaption("SHIFT (+ A/D)", "POWERSLIDE  - SCRUB SPEED"); in.slide = T > 0.3f && T < 1.4f; in.r = T > 0.3f && T < 0.5f; if (T > 1.9f) demoNext(); break;
        case 11: { // manual -> ollie -> nose manual
            if (T < 0.02f) demoTeleport(-44.f, -67.5f, 0.f, 7.5f);
            if (T < 0.3f) { demoCaption("M", "MANUAL  (W/S TO BALANCE)"); }
            if (T > 0.3f && T < 0.3f + dt * 1.5f) pend.manualP = true;
            balance();
            if (T > 1.9f && g_demoPh == 0) { demoCaption("SPACE, THEN N IN THE AIR", "OLLIE INTO A NOSE MANUAL"); g_demoPh = 1; g_demoMark = T; }
            if (g_demoPh == 1) { in.space = T - g_demoMark < 0.35f; if (S.st == ST_AIR) { g_demoPh = 2; g_demoMark = T; } }
            if (g_demoPh == 2) { if (T - g_demoMark > 0.1f && T - g_demoMark < 0.12f + dt) pend.noseP = true; if (S.st == ST_GROUND && S.manual) { g_demoPh = 3; g_demoMark = T; } if (T - g_demoMark > 3.f) demoNext(); }
            if (g_demoPh == 3) { balance(); if (T - g_demoMark > 1.4f) { pend.noseP = true; g_demoPh = 4; g_demoMark = T; } }
            if (g_demoPh == 4) { if (T - g_demoMark > 1.0f) demoNext(); }
            if (S.st == ST_BAIL && g_demoPh < 4) { g_demoPh = 4; g_demoMark = T; }
        } break;
        case 10: { // replay
            if (g_demoPh == 0) { demoCaption("Z", "INSTANT REPLAY - VX1000 FISHEYE + SLOW-MO"); in.d = true; if (T > 0.8f) { if (startReplay()) g_demoPh = 1; else demoNext(); } }
            else if (!g_rp.active) demoNext();
        } break;
        // ---------------- plaza: grinds ----------------
        case 12: case 13: case 14: case 15: case 16: {
            struct G { const char* rail; int nth; float zOff; const char* keys; const char* name; int dir; };
            static const G gs[5] = {{"HUB LEDGE", 0, -0.25f, "L", "50-50 GRIND  (A/D BALANCE)", 0},
                                    {"EMBARCADERO LEDGE", 0, -0.25f, "A + L", "BOARDSLIDE", 3},
                                    {"EMBARCADERO LEDGE", 3, 0.25f, "D + L", "SMITH GRIND", 4},
                                    {"GRANITE LEDGE", 1, 0.25f, "W + L", "NOSEGRIND", 1},
                                    {"HUB LEDGE", 2, -0.25f, "W + A + L", "CROOKED GRIND", 6}};
            const G& g = gs[g_demoStep - 12];
            int ri = demoRail(g.rail, g.nth); if (ri < 0) { demoNext(); break; }
            const Rail& R = g_rails[ri];
            if (g_demoPh == 0) {
                demoCaption(g.keys, g.name);
                if (g_demoStep == 12) g_cam.mode = CAM_CHASE;
                if (g_demoStep == 14) { g_cam.mode = CAM_HIGH; g_cam.labelT = 2.f; }
                if (g_demoStep == 15) { g_cam.mode = CAM_CHASE; g_cam.labelT = 2.f; }
                demoTeleport(R.p[0].x - 6.5f, R.p[0].z + g.zOff, 0.f, 8.0f); g_demoPh = 1; g_demoMark = T;
            }
            if (g_demoPh == 1) {
                if (T - g_demoMark > 0.4f && S.pos.x > R.p[0].x - 1.5f && S.st == ST_GROUND) {
                    pend.grindP = true; in.u = g.dir == 1 || g.dir == 6; in.d = g.dir == 2; in.l = g.dir == 3 || g.dir == 6; in.r = g.dir == 4; g_demoPh = 2; g_demoMark = T;
                }
            } else if (g_demoPh == 2) {
                balance();
                if (S.st == ST_GRIND && ((S.segT > 0.75f && S.seg + 2 >= (int)R.p.size() && T - g_demoMark > 1.2f) || T - g_demoMark > 2.4f)) { in = Input(); in.space = false; pend.flipP = g_demoStep == 13; g_demoPh = 3; g_demoMark = T; }
                if (S.st == ST_GROUND && T - g_demoMark > 0.8f && g_demoSawAir) { g_demoPh = 3; g_demoMark = T; }
                if (T - g_demoMark > 6.f) { g_demoPh = 3; g_demoMark = T; }
            } else if (g_demoPh == 3) { if (landed(0.6f) || T - g_demoMark > 3.5f) demoNext(); }
        } break;
        case 17: { // kink rail down the stairs
            int ri = demoRail("KINK RAIL", 0);
            if (g_demoPh == 0) { demoCaption("L", "KINK RAIL - DOWN THE STAIR SET"); g_cam.mode = CAM_CHASE; demoTeleport(-52.f, g_rails[ri].p[0].z - 0.2f, 0.f, 6.5f); g_demoPh = 1; g_demoMark = T; }
            if (g_demoPh == 1 && T - g_demoMark > 0.3f && S.pos.x > g_rails[ri].p[0].x - 1.6f && S.st == ST_GROUND) { pend.grindP = true; g_demoPh = 2; g_demoMark = T; }
            if (g_demoPh == 2) { balance(); if (landed(0.7f) || T - g_demoMark > 6.f) demoNext(); }
        } break;
        case 18: { // 8 stair kickflip
            if (g_demoPh == 0) { demoCaption("HOLD SPACE ... J AT THE EDGE", "KICKFLIP THE 8 STAIR"); demoTeleport(-60.f, -27.f, 0.f, 4.f); g_demoPh = 1; }
            if (g_demoPh == 1) { in.u = S.pos.x < -47.f; in.space = S.pos.x > -44.5f; if (S.pos.x > -39.5f && S.st == ST_GROUND) { pend.flipP = true; g_demoPh = 2; } }
            if (g_demoPh == 2) { if (landed(0.8f) || (g_demoSawBail && landed(0.3f))) demoNext(); }
        } break;
        case 19: {
            if (g_demoPh == 0) { demoCaption("Z", "REPLAY THE STAIR KICKFLIP"); in.d = true; if (T > 0.5f) { if (startReplay()) g_demoPh = 1; else demoNext(); } }
            else if (!g_rp.active) demoNext();
        } break;
        // ---------------- street life ----------------
        case 20: { // hydrant geyser boost
            V3 h = g_hydrantPos.size() > 5 ? g_hydrantPos[5] : V3(-45, PL, 5.6f);
            if (g_demoPh == 0) { demoCaption("OLLIE A HYDRANT", "GEYSER = HYDRO BOOST!"); demoTeleport(h.x - 11.f, h.z, 0.f, 6.5f); g_demoPh = 1; }
            if (g_demoPh == 1) { in.space = S.pos.x > h.x - 6.5f; if (S.pos.x > h.x - 2.3f && S.st == ST_GROUND) { in.space = false; g_demoPh = 2; g_demoMark = T; } }
            if (g_demoPh == 2 && S.st == ST_AIR && S.vel.y > 8.f) { demoCaption("W + J  THEN HOLD S + K", "360 FLIP + TAILGRAB ON THE BOOST"); pend.flipP = true; in.u = true; g_demoPh = 3; g_demoMark = T; }
            if (g_demoPh == 3) { if (S.flip < 0 && S.st == ST_AIR) { in.d = true; in.grab = S.vel.y > -3.f; if (S.grab < 0 && S.vel.y > -3.f && S.grabIdx < 0) pend.grabP = true; } if (landed(0.8f)) demoNext(); }
            if (g_demoPh == 2 && T - g_demoMark > 3.f) demoNext();
        } break;
        case 21: { // delivery bot hippie hop
            if (g_bots.size() < 4) { demoNext(); break; }
            Bot& b = g_bots[3];
            if (g_demoPh == 0) {
                demoCaption("SPACE OVER A DELIVERY BOT", "BOT HIPPIE HOP"); V3 f(std::cos(b.yaw), 0, std::sin(b.yaw));
                V3 st = b.pos + f * 10.f; demoTeleport(st.x, st.z, b.yaw + PI, 5.5f); g_demoPh = 1;
            }
            if (g_demoPh == 1) { float d = hlen(b.pos - S.pos); in.space = d < 5.5f; V3 to = flat(b.pos - S.pos); float want = std::atan2(to.z, to.x); float e = wrapAngle(want - S.heading); in.l = e < -0.05f && d > 3.f; in.r = e > 0.05f && d > 3.f;
                if (d < 2.0f && S.st == ST_GROUND) { in.space = false; g_demoPh = 2; g_demoMark = T; } if (T > 6.f) demoNext(); }
            if (g_demoPh == 2 && (landed(0.9f) || T - g_demoMark > 4.f)) demoNext();
        } break;
        case 22: { // robotaxi hop
            int vi = -1; for (size_t i = 0; i < g_veh.size(); i++) if (g_veh[i].type == VT_ROBOTAXI && std::fabs(g_veh[i].pos.z - 19.5f) < 0.6f && std::fabs(g_veh[i].pos.x) < 60.f) { vi = (int)i; break; }
            if (g_demoPh == 0) {
                if (vi < 0) { if (T > 8.f) demoNext(); demoCaption("WAITING FOR A ROBOTAXI...", ""); break; }
                Vehicle& v = g_veh[vi]; V3 f(std::cos(v.yaw), 0, std::sin(v.yaw));
                demoCaption("FULL OLLIE OVER A ROBOTAXI", "ROBOTAXI HOP  (IT YIELDS + FLASHES)");
                V3 st = v.pos + f * 24.f; bool clear = true;
                for (auto& b : g_dyn) if (hlen(b.c - V3(st.x, 0, 19.5f)) < 5.5f) clear = false;
                if (!clear) { if (T > 10.f) demoNext(); break; }
                demoTeleport(st.x, 19.5f, v.yaw + PI, 9.0f); g_demoPh = 1; g_demoMark = T; g_demoLandT = 0;
            }
            if (g_demoPh == 1 && vi >= 0) {
                Vehicle& v = g_veh[vi]; float gap = hlen(v.pos - S.pos) - v.hl;
                V3 toCar = norm(flat(v.pos - S.pos)); float closing = std::max(0.5f, dot(S.fwd() * S.speed - v.vel, toCar));
                float ttc = gap / closing;
                in.space = ttc < 1.3f;
                if (g_demoTrace && ((int)(T * 60) % 6 == 0)) fprintf(stderr, "   car spd %.2f gap %.2f closing %.2f ttc %.2f\n", v.speed, gap, closing, ttc);
                if (ttc < 0.36f && S.st == ST_GROUND && S.charge > 0.9f) { in.space = false; g_demoPh = 2; g_demoMark = T; }
                if (T - g_demoMark > 8.f) demoNext();
            }
            if (g_demoPh == 2) { in.d = S.st == ST_GROUND; if (landed(0.7f) || T - g_demoMark > 5.f) demoNext(); }
        } break;
        case 23: { // quarter pipe, filmer cam
            if (g_demoPh == 0) { demoCaption("C = FILMER CAM   |   QP: HOLD W + K", "QUARTER PIPE VERT AIR + NOSEGRAB"); g_cam.mode = CAM_FILMER; g_cam.labelT = 2.f; demoTeleport(33.f, -28.f, 0.f, 13.5f); g_demoPh = 1; g_demoMark = T; }
            if (g_demoPh == 1) { if (S.st == ST_AIR && S.vertAir) { g_demoPh = 2; g_demoMark = T; } if (T > 6.f) demoNext(); }
            if (g_demoPh == 2) { if (S.st == ST_AIR) { in.u = true; in.grab = S.vel.y > -4.f; if (T - g_demoMark > 0.08f && T - g_demoMark < 0.1f + dt) pend.grabP = true; } if (landed(1.0f)) { g_demoPh = 3; g_demoMark = T; } }
            if (g_demoPh == 3) { if (T - g_demoMark > 0.4f) { g_cam.mode = CAM_CHASE; demoNext(); } }
        } break;
        case 24: { // bail
            if (g_demoPh == 0) { demoCaption("LATE FLIP = BAIL", "RAGDOLL SLAM (TIMING MATTERS!)"); demoTeleport(-16.f, -22.f, 0.f, 7.f); g_demoPh = 1; g_demoMark = T; }
            if (g_demoPh == 1 && T - g_demoMark > 0.6f) { in.space = T - g_demoMark < 0.75f; if (S.st == ST_AIR) { g_demoPh = 2; } }
            if (g_demoPh == 2 && S.st == ST_AIR && S.vel.y < -2.6f) { pend.flipP = true; in.u = true; g_demoPh = 3; g_demoMark = T; }
            if (g_demoPh == 3 && (landed(0.5f) || T - g_demoMark > 5.f)) demoNext();
            if (g_demoPh == 2 && S.st == ST_GROUND && T - g_demoMark > 2.f) demoNext();
        } break;
        case 25: {
            if (g_demoPh == 0) { demoCaption("Z", "REPLAY THE SLAM"); if (T > 0.3f) { if (startReplay()) g_demoPh = 1; else demoNext(); } }
            else if (!g_rp.active) demoNext();
        } break;
        case 26: demoCaption("ENTER = 2-MIN SESSION   H = ALL CONTROLS", "THANKS FOR WATCHING - NOW GO SKATE!"); in.u = T < 1.f && S.speed < 4.f; if (T > 4.5f) { g_demoDone = true; return false; } break;
        default: g_demoDone = true; return false;
    }
    laneKeep();
    return true;
}
static void drawDemoCaption() {
    if (g_demoDone || g_demoKeys.empty() || g_rp.active) return;
    Hud& h = g_hud; float W = h.W, H = h.H; float u = std::max(1.f, std::floor(H / 300.f));
    float s1 = u * 2.0f, s2 = u * 1.1f;
    float w = std::max(Hud::textW(g_demoKeys, s1), Hud::textW(g_demoName, s2)) + u * 16;
    float bh = u * 30, x = (W - w) * 0.5f, y = H * 0.845f;
    h.rect(x, y, w, bh, V4(0.02f, 0.03f, 0.06f, 0.72f)); h.rect(x, y, w, std::max(1.f, u * 0.7f), hexc(0x5ce1e6));
    h.textC(W * 0.5f, y + u * 4, g_demoKeys, s1, hexc(0xffd23f));
    h.textC(W * 0.5f, y + u * 20, g_demoName, s2, V4(1, 1, 1, 0.9f));
    char buf[32]; snprintf(buf, sizeof buf, "DEMO %d/26", std::min(g_demoStep + 1, 26)); h.text(u * 6, H - u * 12, buf, u * 1.0f, V4(1, 1, 1, 0.5f));
}

// ---------------------------------------------------------------------------
//  main
// ---------------------------------------------------------------------------

static void saveShot(const char* path, int w, int h) {
    std::vector<uint8_t> px((size_t)w * h * 4);
    glReadPixels(0, 0, w, h, GL_RGBA, GL_UNSIGNED_BYTE, px.data());
    SDL_Surface* s = SDL_CreateRGBSurfaceWithFormat(0, w, h, 32, SDL_PIXELFORMAT_ABGR8888);
    if (!s) return;
    for (int y = 0; y < h; y++) memcpy((uint8_t*)s->pixels + (size_t)y * s->pitch, px.data() + (size_t)(h - 1 - y) * w * 4, (size_t)w * 4);
    SDL_SaveBMP(s, path); SDL_FreeSurface(s);
    fprintf(stderr, "saved %s\n", path);
}

int main(int argc, char** argv) {
    bool autotest = false, demo = false; const char* recordPath = nullptr;
    for (int i = 1; i < argc; i++) {
        if (!strcmp(argv[i], "--autotest")) autotest = true;
        else if (!strcmp(argv[i], "--demo")) demo = true;
        else if (!strcmp(argv[i], "--step") && i + 1 < argc) { demo = true; g_demoStep = atoi(argv[++i]); g_demoStopAfter = g_demoStep; g_demoTrace = true; autotest = true; }
        else if (!strcmp(argv[i], "--record") && i + 1 < argc) { recordPath = argv[++i]; demo = true; }
    }
    bool record = recordPath != nullptr;
    if (SDL_Init(SDL_INIT_VIDEO | SDL_INIT_AUDIO | SDL_INIT_TIMER) != 0) { fprintf(stderr, "SDL_Init failed: %s\n", SDL_GetError()); return 1; }
    SDL_GL_SetAttribute(SDL_GL_CONTEXT_MAJOR_VERSION, 3);
    SDL_GL_SetAttribute(SDL_GL_CONTEXT_MINOR_VERSION, 3);
    SDL_GL_SetAttribute(SDL_GL_CONTEXT_PROFILE_MASK, SDL_GL_CONTEXT_PROFILE_CORE);
    SDL_GL_SetAttribute(SDL_GL_CONTEXT_FLAGS, SDL_GL_CONTEXT_FORWARD_COMPATIBLE_FLAG);
    SDL_GL_SetAttribute(SDL_GL_DOUBLEBUFFER, 1);
    SDL_GL_SetAttribute(SDL_GL_DEPTH_SIZE, 24);
    SDL_Window* win = SDL_CreateWindow("SF Street Session '26", SDL_WINDOWPOS_CENTERED, SDL_WINDOWPOS_CENTERED, record ? 1280 : 1600, record ? 720 : 900,
                                       SDL_WINDOW_OPENGL | SDL_WINDOW_RESIZABLE | SDL_WINDOW_ALLOW_HIGHDPI);
    if (!win) { fprintf(stderr, "SDL_CreateWindow failed: %s\n", SDL_GetError()); SDL_Quit(); return 1; }
    SDL_GLContext ctx = SDL_GL_CreateContext(win);
    if (!ctx) { fprintf(stderr, "OpenGL 3.3 core context failed: %s\n", SDL_GetError()); SDL_DestroyWindow(win); SDL_Quit(); return 1; }
    SDL_GL_MakeCurrent(win, ctx);
    if (!loadGL()) { fprintf(stderr, "Could not load required OpenGL functions.\n"); return 1; }
    if (record) SDL_GL_SetSwapInterval(0);
    else if (SDL_GL_SetSwapInterval(-1) != 0) SDL_GL_SetSwapInterval(1);
    fprintf(stderr, "GL: %s | %s\n", (const char*)glGetString(GL_VERSION), (const char*)glGetString(GL_RENDERER));

    // ---- build the world ----
    Uint64 tBuild = SDL_GetPerformanceCounter();
    initFont(); initHill();
    Canvas* atlas = buildAtlas();
    Mesh world; buildWorld(world); buildStreetcarWires(world);
    initVehicles(); initPeds(); initBots(); initBirds(); initLetters(); initBoats(); initFog();
    buildBoardMesh(); initSkaterLook();
    Mesh water; buildWaterMesh(water);
    g_r.init(); g_r.uploadAtlas(*atlas); delete atlas;
    GpuMesh gWorld, gWater, gDyn, gSoft, gAdd, gFog, gHud;
    gWorld.upload(world, false); gWater.upload(water, false);
    fprintf(stderr, "world: %zu verts, %zu solids, %zu rails, %zu gaps, build %.2fs\n", world.v.size(), g_solids.size(), g_rails.size(), g_gaps.size(),
            (SDL_GetPerformanceCounter() - tBuild) / (double)SDL_GetPerformanceFrequency());
    world.v.clear(); world.v.shrink_to_fit(); water.v.clear(); water.v.shrink_to_fit();
    int dw = 1600, dh = 900; SDL_GL_GetDrawableSize(win, &dw, &dh); g_r.resize(dw, dh);
    if (record) g_audioOffline = true; else initAudio();
    FILE* vpipe = nullptr; std::vector<int16_t> recAudio; std::vector<uint8_t> recPx;
    if (record) {
        char cmd[1024];
        snprintf(cmd, sizeof cmd, "ffmpeg -y -loglevel error -f rawvideo -pix_fmt rgba -s %dx%d -r 60 -i - -vf vflip -c:v libx264 -preset medium -crf 19 -pix_fmt yuv420p \"%s\"", dw, dh, recordPath);
#ifdef _WIN32
        vpipe = _popen(cmd, "wb");
#else
        vpipe = popen(cmd, "w");
#endif
        if (!vpipe) { fprintf(stderr, "could not start ffmpeg\n"); return 1; }
    }
    if (demo) { g_titleT = 0; g_logPopups = true; }
    g_ring.resize(REPLAY_CAP);
    const Spot& sp0 = g_spots[0];
    resetSkaterAt(V3(sp0.p.x, 400.f, sp0.p.z), sp0.heading);
    snapshotRS(); computePose(0.f);
    for (int i = 0; i < 30; i++) updateCamera(1.f / 60.f);

    V3 sunDir = norm(V3(0.58f, 0.62f, -0.30f)); V3 sunCol(1.55f, 1.42f, 1.22f);
    Mesh dyn, soft, add, fogM;
    bool running = true; Uint64 prev = SDL_GetPerformanceCounter(); double acc = 0; const double STEP = 1.0 / 120.0;
    Keys pend; float fpsT = 0; int fpsN = 0; float fps = 60; double wall = 0; int shotN = 0;
    float autoNext = 0; int autoStage = 0; bool wantShot = false; int autoRail = 0; bool autoW = false, autoSpace = false, autoA = false, autoD = false, autoK = false;
    while (running) {
        SDL_Event e;
        while (SDL_PollEvent(&e)) {
            if (e.type == SDL_QUIT) running = false;
            else if (e.type == SDL_WINDOWEVENT && (e.window.event == SDL_WINDOWEVENT_SIZE_CHANGED || e.window.event == SDL_WINDOWEVENT_RESIZED)) {
                SDL_GL_GetDrawableSize(win, &dw, &dh); if (dw > 0 && dh > 0) g_r.resize(dw, dh);
            } else if (e.type == SDL_KEYDOWN && !e.key.repeat) {
                SDL_Keycode k = e.key.keysym.sym;
                if (k == SDLK_ESCAPE) { if (g_rp.active) endReplay(); else if (g_showHelp) g_showHelp = false; else running = false; }
                else if (g_rp.active) { if (k == SDLK_z) endReplay(); }
                else if (k == SDLK_j) pend.flipP = true;
                else if (k == SDLK_k) pend.grabP = true;
                else if (k == SDLK_l) pend.grindP = true;
                else if (k == SDLK_m) pend.manualP = true;
                else if (k == SDLK_n) pend.noseP = true;
                else if (k == SDLK_c) { g_cam.mode = (g_cam.mode + 1) % 3; g_cam.labelT = 2.f; g_cam.init = false; sfx(SFX_CLICK, 0.5f, 1.f); }
                else if (k == SDLK_z) startReplay();
                else if (k == SDLK_b) { g_beatOn = !g_beatOn; popup(g_beatOn ? "LO-FI BEAT ON" : "BEAT OFF", hexc(0x9fd8ff)); }
                else if (k == SDLK_h || k == SDLK_F1) { g_showHelp = !g_showHelp; g_titleT = 0; }
                else if (k == SDLK_RETURN || k == SDLK_KP_ENTER) {
                    g_mode = 1; g_sessionT = 120.f; g_sessionOver = false; g_score = 0; g_combo.clear(); g_lettersGot = 0;
                    for (auto& L : g_letters) L.got = false;
                    resetSkaterAt(V3(sp0.p.x, 400.f, sp0.p.z), sp0.heading); g_cam.init = false;
                    popup("2-MINUTE SESSION - GO!", hexc(0x7CFFB2), 2); sfx(SFX_GONG, 0.8f, 1.2f); g_titleT = 0;
                } else if (k == SDLK_f && g_sessionOver) { g_sessionOver = false; g_mode = 0; }
                else if (k == SDLK_r) { if (S.st != ST_BAIL) { V3 p = S.lastSafe; resetSkaterAt(V3(p.x, p.y + 1.5f, p.z), S.heading); g_cam.init = false; } }
                else if (k >= SDLK_1 && k <= SDLK_5) { int i = (int)(k - SDLK_1); if (i < (int)g_spots.size()) { resetSkaterAt(V3(g_spots[i].p.x, 400.f, g_spots[i].p.z), g_spots[i].heading); g_cam.init = false; popup(g_spots[i].name, hexc(0x9fd8ff)); } }
            }
        }
        Uint64 now = SDL_GetPerformanceCounter(); double fdt = (now - prev) / (double)SDL_GetPerformanceFrequency(); prev = now;
        if (fdt > 0.1) fdt = 0.1;
        if (autotest || record) fdt = 1.0 / 60.0;
        wall += fdt;
        fpsT += (float)fdt; fpsN++; if (fpsT > 1.f) { fps = fpsN / fpsT; if (autotest) fprintf(stderr, "fps %.1f  st %d  pos %.1f %.1f %.1f  spd %.1f  score %lld\n", fps, S.st, S.pos.x, S.pos.y, S.pos.z, g_sk.speed, g_score); fpsT = 0; fpsN = 0; }
        // ---- scripted test driver ----
        if (autotest && !demo) {
            float t = (float)wall; float lt = t - autoNext;
            autoW = autoSpace = autoA = autoD = autoK = false;
            auto next = [&](int s) { autoStage = s; autoNext = t; };
            static bool flag1 = false, flag2 = false; static float grindT = 0;
            switch (autoStage) {
                case 0: autoW = t > 0.5f && t < 4.f; autoSpace = t > 4.2f && t < 4.7f;
                    if (t > 2.0f && !flag1) { wantShot = true; flag1 = true; }
                    if (t > 4.75f) { pend.flipP = true; next(1); flag1 = false; } break;
                case 1: autoSpace = t > 6.4f && t < 6.8f; autoD = autoK = t > 7.0f && t < 7.4f;
                    if (t > 4.9f && !flag1) { wantShot = true; flag1 = true; }
                    if (t > 7.3f && !flag2) { wantShot = true; flag2 = true; }
                    if (t > 9.5f) { startReplay(); next(2); flag1 = flag2 = false; } break;
                case 2: if (lt > 1.5f && !flag1) { wantShot = true; flag1 = true; }
                    if (lt > 3.1f && !flag2) { wantShot = true; flag2 = true; }
                    if (lt > 4.0f) { endReplay(); resetSkaterAt(V3(-56, 400, -24), 0); g_cam.init = false; next(3); flag1 = flag2 = false; } break;
                case 3: autoW = S.pos.x < -43.f && S.st == ST_GROUND; autoSpace = S.pos.x > -42.5f && S.pos.x < -39.4f && S.st == ST_GROUND;
                    if (S.st == ST_AIR && S.pos.x > -35.f && !flag1) { wantShot = true; flag1 = true; }
                    if (flag1 && S.st != ST_AIR && !flag2) { flag2 = true; grindT = lt; }
                    if ((flag2 && lt - grindT > 0.4f && lt - grindT < 0.42f)) wantShot = true;
                    if ((flag2 && lt - grindT > 2.0f) || lt > 12.f) {
                        fprintf(stderr, "stairs done: score %lld st %d\n", g_score, S.st);
                        int ri = -1; for (size_t i = 0; i < g_rails.size(); i++) { fprintf(stderr, "rail %zu %s kind %d n %zu p0 %.1f %.1f %.1f\n", i, g_rails[i].name.c_str(), g_rails[i].kind, g_rails[i].p.size(), g_rails[i].p[0].x, g_rails[i].p[0].y, g_rails[i].p[0].z); if (ri < 0 && g_rails[i].name == "HUB LEDGE") ri = (int)i; }
                        if (ri < 0) ri = 0;
                        const Rail& R = g_rails[ri]; V3 d = norm(flat(R.p[1] - R.p[0]));
                        V3 st = R.p[0] - d * 5.f; resetSkaterAt(V3(st.x, R.p[0].y + 0.3f, st.z), std::atan2(d.z, d.x)); S.speed = 6.5f; g_cam.init = false;
                        autoRail = ri; next(4); flag1 = flag2 = false; grindT = 0;
                    } break;
                case 4: { const Rail& R = g_rails[autoRail]; V3 d = norm(flat(R.p[1] - R.p[0])); float along = dot(flat(S.pos - R.p[0]), d);
                    if (!flag1 && along > -1.3f && S.st == ST_GROUND) { pend.grindP = true; flag1 = true; }
                    if (S.st == ST_GRIND) { grindT += (float)fdt; autoA = S.bal > 0.15f; autoD = S.bal < -0.15f; }
                    if (grindT > 0.35f && !flag2) { wantShot = true; flag2 = true; fprintf(stderr, "grinding %s\n", GRIND_NAMES[S.gType]); }
                    if (lt > 4.5f) { fprintf(stderr, "grind test: grindT %.2f score %lld\n", grindT, g_score); resetSkaterAt(V3(-2, 400, -10), -PI / 2); S.speed = 6.f; g_cam.init = false; next(5); flag1 = flag2 = false; } } break;
                case 5: if (!flag1 && lt > 0.3f) { pend.manualP = true; flag1 = true; }
                    if (S.manual) { autoW = S.bal < -0.1f; }
                    if (lt > 0.9f && !flag2) { wantShot = true; flag2 = true; fprintf(stderr, "manual %d bal %.2f\n", (int)S.manual, S.bal); }
                    if (lt > 1.6f) { skaterBail("AUTOTEST BAIL"); next(6); flag1 = flag2 = false; } break;
                case 6: if (lt > 0.7f && !flag1) { wantShot = true; flag1 = true; }
                    if (lt > 3.3f) { fprintf(stderr, "after bail st %d\n", S.st); g_showHelp = true; next(7); flag1 = false; } break;
                case 7: if (lt > 0.5f && !flag1) { wantShot = true; flag1 = true; }
                    if (lt > 1.0f) running = false; break;
            }
        }
        const Uint8* ks = SDL_GetKeyboardState(nullptr);
        Input in;
        in.l = ks[SDL_SCANCODE_A] || ks[SDL_SCANCODE_LEFT] || autoA; in.r = ks[SDL_SCANCODE_D] || ks[SDL_SCANCODE_RIGHT] || autoD;
        in.u = ks[SDL_SCANCODE_W] || ks[SDL_SCANCODE_UP] || autoW; in.d = ks[SDL_SCANCODE_S] || ks[SDL_SCANCODE_DOWN];
        in.space = ks[SDL_SCANCODE_SPACE] || autoSpace; in.flip = ks[SDL_SCANCODE_J]; in.grab = ks[SDL_SCANCODE_K] || autoK; in.grind = ks[SDL_SCANCODE_L];
        in.slide = ks[SDL_SCANCODE_LSHIFT] || ks[SDL_SCANCODE_RSHIFT];
        if (autoK && autoStage >= 1) { in.grabP = false; }
        if (g_showHelp) { in = Input(); }
        if (demo) { if (!demoDrive((float)fdt, in, pend)) { if (record || g_demoTrace) running = false; else demo = false; } }
        // ---- simulation ----
        if (!g_rp.active) {
            acc += fdt; int steps = 0;
            while (acc >= STEP && steps < 8) {
                Input si = in;
                si.flipP = pend.flipP; si.grabP = pend.grabP; si.grindP = pend.grindP; si.manualP = pend.manualP; si.noseP = pend.noseP;
                if (autotest && autoK && S.st == ST_AIR && S.grab < 0 && S.flip < 0) si.grabP = true;
                pend = Keys();
                float dt = (float)STEP;
                g_time += dt;
                updateVehicles(dt); updatePeds(dt); updateBots(dt); updateBirds(dt); updateProps(dt);
                updateSkater(dt, si);
                updateParticles(dt); updateFog(dt);
                for (auto& p : g_popups) p.t -= dt;
                g_popups.erase(std::remove_if(g_popups.begin(), g_popups.end(), [](const Popup& p) { return p.t <= 0; }), g_popups.end());
                if (g_mode == 1 && !g_sessionOver) {
                    float before = g_sessionT; g_sessionT -= dt;
                    if (g_sessionT < 5.f && std::floor(before) != std::floor(g_sessionT) && g_sessionT > 0) sfx(SFX_CLICK, 1.f, 1.6f);
                    if (g_sessionT <= 0) {
                        if (g_combo.active && S.st != ST_BAIL) bankCombo();
                        g_sessionOver = true; g_mode = 0; if (g_score > g_bestSession) g_bestSession = g_score; if (g_score > g_best) g_best = g_score;
                        sfx(SFX_GONG, 1.f, 0.9f); sfx(SFX_CHEER, 0.8f, 1.f); popup("TIME!", hexc(0xffd23f), 2);
                    }
                }
                snapshotRS(); recordFrame(); g_frame++;
                acc -= STEP; steps++;
            }
            if (steps == 8) acc = 0;
            updateCamera((float)fdt);
        } else {
            g_time += (float)fdt; g_rp.realT += (float)fdt;
            updateParticles((float)fdt * 0.3f); updateFog((float)fdt);
            double tsec = (g_rp.t - g_rp.apex) / 120.0;
            g_rp.rate = 1.f - 0.75f * (float)std::exp(-(tsec / 0.35) * (tsec / 0.35));
            if (g_rp.t < g_rp.e) g_rp.t = std::min((double)g_rp.e, g_rp.t + fdt * 120.0 * g_rp.rate);
            else { g_rp.hold += (float)fdt; if (g_rp.hold > 0.8f) endReplay(); }
        }
        g_titleT -= (float)fdt; g_cam.labelT -= (float)fdt;
        for (auto& p : g_peds) if (p.bubbleT > 0 && g_rp.active) {}

        // ---- choose what to render (live or replay) ----
        SkPose renderPose = S.pose; V3 camPos, camLook; float fov;
        if (g_rp.active) {
            long long f0 = (long long)std::floor(g_rp.t); long long f1 = std::min(f0 + 1, g_rp.e); float ft = (float)(g_rp.t - f0);
            const RFrame& A = g_ring[(size_t)(f0 % REPLAY_CAP)]; const RFrame& B = g_ring[(size_t)(f1 % REPLAY_CAP)];
            renderPose = lerpPose(A.pose, B.pose, ft);
            g_vehRS = A.veh; g_pedRS = A.peds;
            for (size_t i = 0; i < A.veh.size() && i < B.veh.size(); i++) { g_vehRS[i].pos = lerp3(A.veh[i].pos, B.veh[i].pos, ft); }
            for (size_t i = 0; i < A.peds.size() && i < B.peds.size(); i++) { g_pedRS[i].pos = lerp3(A.peds[i].pos, B.peds[i].pos, ft); }
            for (size_t i = 0; i < A.bots.size() && i < g_bots.size(); i++) { g_bots[i].pos = A.bots[i].pos; g_bots[i].yaw = A.bots[i].yaw; g_bots[i].tip = A.bots[i].tip; g_bots[i].state = A.bots[i].state; }
            replayCamera(renderPose, (float)fdt, camPos, camLook, fov);
        } else { camPos = g_cam.pos; camLook = g_cam.look; fov = g_cam.fov; }
        if (dw <= 0 || dh <= 0) { SDL_Delay(16); continue; }
        float aspect = dw / (float)dh;
        M4 view = m4look(camPos, camLook, V3(0, 1, 0));
        M4 proj = m4persp(fov * PI / 180.f, aspect, 0.08f, 3500.f);
        M4 VP = proj * view;
        g_camPos = camPos; g_camFwd = norm(camLook - camPos); g_camRight = norm(cross(g_camFwd, V3(0, 1, 0))); g_camUp = cross(g_camRight, g_camFwd);

        // ---- dynamic geometry ----
        dyn.clear(); soft.clear(); add.clear(); fogM.clear();
        drawVehicles(dyn); drawPeds(dyn); drawBots(dyn); drawBirds(dyn); drawLetters(dyn); drawBoats(dyn);
        drawSkater(dyn, renderPose);
        buildParticleMesh(soft, add);
        float fogLevel = 0.75f + 0.25f * std::sin(g_time * 0.03f);
        buildFogMesh(fogM, fogLevel);
        gDyn.upload(dyn, true); gSoft.upload(soft, true); gAdd.upload(add, true); gFog.upload(fogM, true);

        float fogDen = 0.0021f + 0.0011f * (0.5f + 0.5f * std::sin(g_time * 0.045f));
        V3 fogCol(0.80f, 0.82f, 0.85f);
        auto setCommon = [&](GLuint p, const V3& cp) {
            glUseProgram(p); setV3(p, "uSunDir", sunDir); setV3(p, "uSunCol", sunCol); setV3(p, "uCamPos", cp);
            glUniform1f(U(p, "uTime"), g_time); setV3(p, "uFogCol", fogCol); glUniform1f(U(p, "uFogDen"), fogDen);
        };
        // ---- shadow pass ----
        V3 focus = renderPose.bail ? renderPose.rag[RJ_PELVIS] : renderPose.pos;
        focus = lerp3(focus, camPos, 0.25f);
        float ext = 55.f;
        M4 lview = m4look(focus + sunDir * 150.f, focus, V3(0, 1, 0));
        M4 lproj = m4ortho(-ext, ext, -ext, ext, 1.f, 400.f);
        M4 lightVP = lproj * lview;
        { V4 o = m4v4(lightVP, V4(0, 0, 0, 1)); float hr = g_r.shadowRes * 0.5f; float ox = o.x * hr, oy = o.y * hr;
          float rx = std::round(ox) - ox, ry = std::round(oy) - oy; M4 snap = m4trans(V3(rx / hr, ry / hr, 0)); lightVP = snap * lightVP; }
        glEnable(GL_DEPTH_TEST); glDepthFunc(GL_LEQUAL); glDepthMask(GL_TRUE); glDisable(GL_BLEND);
        glBindFramebuffer(GL_FRAMEBUFFER, g_r.shadow.fb); glViewport(0, 0, g_r.shadowRes, g_r.shadowRes);
        glClear(GL_DEPTH_BUFFER_BIT);
        glEnable(GL_POLYGON_OFFSET_FILL); glPolygonOffset(2.f, 4.f);
        glUseProgram(g_r.progShadow); setM4(g_r.progShadow, "uVP", lightVP);
        gWorld.draw(); gDyn.draw();
        glDisable(GL_POLYGON_OFFSET_FILL);

        auto drawScene = [&](const M4& vp, const V3& cp, bool mirror, const V4& clip) {
            // sky
            glDisable(GL_DEPTH_TEST); glDepthMask(GL_FALSE);
            setCommon(g_r.progSky, cp); setM4(g_r.progSky, "uInvVP", m4inv(vp));
            glBindVertexArray(g_r.emptyVao); glDrawArrays(GL_TRIANGLES, 0, 3);
            glEnable(GL_DEPTH_TEST); glDepthMask(GL_TRUE);
            // world + dynamic
            GLuint p = g_r.progMain; setCommon(p, cp);
            setM4(p, "uVP", vp); setM4(p, "uLightVP", lightVP); glUniform4f(U(p, "uClip"), clip.x, clip.y, clip.z, clip.w);
            glUniform1i(U(p, "uAtlas"), 0); glUniform1i(U(p, "uShadow"), 1); glUniform1f(U(p, "uMirror"), mirror ? 1.f : 0.f);
            glActiveTexture(GL_TEXTURE0); glBindTexture(GL_TEXTURE_2D, g_r.atlasTex);
            glActiveTexture(GL_TEXTURE1); glBindTexture(GL_TEXTURE_2D, g_r.shadow.depthTex);
            glEnable(GL_BLEND); glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);
            gWorld.draw(); gDyn.draw();
        };
        // ---- reflection pass (planar mirror about the bay surface) ----
        {
            M4 R = m4id(); R.m[5] = -1.f; R.m[13] = 2.f * WATER_Y;
            M4 rvp = VP * R; V3 rcp(camPos.x, 2.f * WATER_Y - camPos.y, camPos.z);
            glBindFramebuffer(GL_FRAMEBUFFER, g_r.refl.fb); glViewport(0, 0, g_r.refl.w, g_r.refl.h);
            glClearColor(0.5f, 0.6f, 0.7f, 1); glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);
            glEnable(GL_CLIP_DISTANCE0);
            drawScene(rvp, rcp, true, V4(0, 1, 0, -WATER_Y + 0.05f));
            glDisable(GL_CLIP_DISTANCE0);
        }
        // ---- main pass ----
        GLuint target = g_r.samples > 0 ? g_r.msaa.fb : g_r.resolve.fb;
        glBindFramebuffer(GL_FRAMEBUFFER, target); glViewport(0, 0, dw, dh);
        glClearColor(0.6f, 0.7f, 0.8f, 1); glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);
        drawScene(VP, camPos, false, V4(0, 0, 0, 1));
        // water
        {
            GLuint p = g_r.progWater; setCommon(p, camPos); setM4(p, "uVP", VP);
            glUniform1i(U(p, "uRefl"), 2); glUniform2f(U(p, "uScreen"), (float)dw, (float)dh);
            glActiveTexture(GL_TEXTURE2); glBindTexture(GL_TEXTURE_2D, g_r.refl.color); glActiveTexture(GL_TEXTURE0);
            glDisable(GL_BLEND); gWater.draw(); glEnable(GL_BLEND);
        }
        // particles + fog banks
        {
            GLuint p = g_r.progPart; setCommon(p, camPos); setM4(p, "uVP", VP);
            glDepthMask(GL_FALSE);
            glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA); gFog.draw(); gSoft.draw();
            glBlendFunc(GL_ONE, GL_ONE); gAdd.draw();
            glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA); glDepthMask(GL_TRUE);
        }
        // ---- resolve + post ----
        if (g_r.samples > 0) {
            glBindFramebuffer(GL_READ_FRAMEBUFFER, g_r.msaa.fb); glBindFramebuffer(GL_DRAW_FRAMEBUFFER, g_r.resolve.fb);
            glBlitFramebuffer(0, 0, dw, dh, 0, 0, dw, dh, GL_COLOR_BUFFER_BIT, GL_NEAREST);
        }
        glBindFramebuffer(GL_FRAMEBUFFER, 0); glViewport(0, 0, dw, dh);
        glDisable(GL_DEPTH_TEST); glDisable(GL_BLEND);
        {
            GLuint p = g_r.progPost; glUseProgram(p);
            glActiveTexture(GL_TEXTURE0); glBindTexture(GL_TEXTURE_2D, g_r.resolve.color); glUniform1i(U(p, "uScene"), 0);
            glUniform1f(U(p, "uReplay"), g_rp.active ? 1.f : 0.f); glUniform1f(U(p, "uTime"), g_time); glUniform2f(U(p, "uRes"), (float)dw, (float)dh);
            float sfx_ = g_rp.active ? 0.f : clampf((g_sk.speed - 9.f) / 10.f, 0.f, 1.f) * 0.7f;
            glUniform1f(U(p, "uSpeedFx"), sfx_);
            glBindVertexArray(g_r.emptyVao); glDrawArrays(GL_TRIANGLES, 0, 3);
        }
        // ---- HUD ----
        g_hud.W = (float)dw; g_hud.H = (float)dh; g_hud.m.clear();
        drawHUD(VP, fps);
        if (demo) drawDemoCaption();
        gHud.upload(g_hud.m, true);
        glEnable(GL_BLEND); glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);
        glUseProgram(g_r.progHud); setM4(g_r.progHud, "uVP", m4ortho(0, (float)dw, (float)dh, 0, -1, 1));
        gHud.draw();
        glEnable(GL_DEPTH_TEST);
        // ---- audio loop parameters ----
        {
            float roll = 0, rough = 0.5f, grind = 0, slide = 0; bool metal = true;
            if (!g_rp.active) {
                if (S.st == ST_GROUND) { roll = std::min(1.2f, std::fabs(S.speed) / 11.f); rough = isRoad(S.pos.x, S.pos.z) ? 0.8f : (S.pos.z < 8 && S.pos.z > SEAWALL_Z ? 0.45f : 0.6f); if (S.manual) roll *= 0.6f; slide = S.slideAmt * std::min(1.f, std::fabs(S.speed) / 6.f); }
                if (S.st == ST_GRIND) { grind = 0.5f + std::min(0.5f, std::fabs(S.gSpeed) / 14.f); int rk = g_rails[S.rail].kind; metal = rk == RK_HANDRAIL || rk == RK_CURB || rk == RK_BAYRAIL || rk == RK_COPING; }
            }
            float wind = std::min(1.f, g_sk.speed / 20.f) * (g_rp.active ? 0.3f : 1.f) + (S.st == ST_AIR ? 0.15f : 0.f);
            float waves = std::exp(-std::max(0.f, camPos.z - SEAWALL_Z) / 45.f) * 0.9f + 0.08f;
            setAudioLoops(roll, rough, grind, metal, slide, wind, waves, g_beatOn, g_rp.active ? 0.75f : 0.9f);
        }
        if (autotest) {
            if (wantShot) { char nm[64]; snprintf(nm, sizeof nm, "shot_%d.bmp", shotN); saveShot(nm, dw, dh); shotN++; wantShot = false; }
            GLenum err = glGetError(); if (err) fprintf(stderr, "GL error 0x%x at t=%.2f\n", err, wall);
        }
        if (record) {
            recPx.resize((size_t)dw * dh * 4);
            glReadPixels(0, 0, dw, dh, GL_RGBA, GL_UNSIGNED_BYTE, recPx.data());
            fwrite(recPx.data(), 1, recPx.size(), vpipe);
            static float abuf[735 * 2];
            audioCallback(nullptr, (Uint8*)abuf, (int)sizeof(abuf));
            for (int i = 0; i < 735 * 2; i++) recAudio.push_back((int16_t)(clampf(abuf[i], -1.f, 1.f) * 32000.f));
            if ((g_frame % 1200) < 2) fprintf(stderr, "rec t=%.1fs step %d\n", wall, g_demoStep);
        }
        SDL_GL_SwapWindow(win);
    }
    if (vpipe) {
#ifdef _WIN32
        _pclose(vpipe);
#else
        pclose(vpipe);
#endif
        std::string wav = std::string(recordPath) + ".wav"; FILE* wf = fopen(wav.c_str(), "wb");
        if (wf) {
            uint32_t dataBytes = (uint32_t)(recAudio.size() * 2), rate = AUDIO_RATE, byteRate = AUDIO_RATE * 4, chunk = 36 + dataBytes, fmtLen = 16;
            uint16_t pcm = 1, ch = 2, align = 4, bits = 16;
            fwrite("RIFF", 1, 4, wf); fwrite(&chunk, 4, 1, wf); fwrite("WAVEfmt ", 1, 8, wf); fwrite(&fmtLen, 4, 1, wf);
            fwrite(&pcm, 2, 1, wf); fwrite(&ch, 2, 1, wf); fwrite(&rate, 4, 1, wf); fwrite(&byteRate, 4, 1, wf); fwrite(&align, 2, 1, wf); fwrite(&bits, 2, 1, wf);
            fwrite("data", 1, 4, wf); fwrite(&dataBytes, 4, 1, wf); fwrite(recAudio.data(), 2, recAudio.size(), wf); fclose(wf);
            fprintf(stderr, "wrote %s (%.1fs)\n", wav.c_str(), recAudio.size() / 2.0 / AUDIO_RATE);
        }
    }
    if (g_audioDev) SDL_CloseAudioDevice(g_audioDev);
    SDL_GL_DeleteContext(ctx); SDL_DestroyWindow(win); SDL_Quit();
    return 0;
}
