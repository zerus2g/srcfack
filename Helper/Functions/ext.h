#define ImCalcTextSize(str) ImGui::CalcTextSize(std::string(str).c_str())

#define calc_size(size, str) CalcTextSizeA(size, FLT_MAX, 0, str.c_str())

static inline ImVec2  operator*(const ImVec2& lhs, const float rhs) { return ImVec2(lhs.x * rhs, lhs.y * rhs); }
static inline ImVec2  operator/(const ImVec2& lhs, const float rhs) { return ImVec2(lhs.x / rhs, lhs.y / rhs); }
static inline ImVec2  operator+(const ImVec2& lhs, const float rhs) { return ImVec2(lhs.x + rhs, lhs.y + rhs); }
static inline ImVec2  operator+(const ImVec2& lhs, const ImVec2& rhs) { return ImVec2(lhs.x + rhs.x, lhs.y + rhs.y); }
static inline ImVec2  operator-(const ImVec2& lhs, const ImVec2& rhs) { return ImVec2(lhs.x - rhs.x, lhs.y - rhs.y); }
static inline ImVec2  operator-(const ImVec2& lhs, const float rhs) { return ImVec2(lhs.x - rhs, lhs.y - rhs); }
static inline ImVec2  operator*(const ImVec2& lhs, const ImVec2& rhs) { return ImVec2(lhs.x * rhs.x, lhs.y * rhs.y); }
static inline ImVec2  operator/(const ImVec2& lhs, const ImVec2& rhs) { return ImVec2(lhs.x / rhs.x, lhs.y / rhs.y); }
static inline ImVec2& operator*=(ImVec2& lhs, const float rhs) { lhs.x *= rhs; lhs.y *= rhs; return lhs; }
static inline ImVec2& operator/=(ImVec2& lhs, const float rhs) { lhs.x /= rhs; lhs.y /= rhs; return lhs; }
static inline ImVec2& operator+=(ImVec2& lhs, const ImVec2& rhs) { lhs.x += rhs.x; lhs.y += rhs.y; return lhs; }
static inline ImVec2& operator-=(ImVec2& lhs, const ImVec2& rhs) { lhs.x -= rhs.x; lhs.y -= rhs.y; return lhs; }
static inline ImVec2& operator*=(ImVec2& lhs, const ImVec2& rhs) { lhs.x *= rhs.x; lhs.y *= rhs.y; return lhs; }
static inline ImVec2& operator/=(ImVec2& lhs, const ImVec2& rhs) { lhs.x /= rhs.x; lhs.y /= rhs.y; return lhs; }
static inline ImVec4  operator+(const ImVec4& lhs, const ImVec4& rhs) { return ImVec4(lhs.x + rhs.x, lhs.y + rhs.y, lhs.z + rhs.z, lhs.w + rhs.w); }
static inline ImVec4  operator-(const ImVec4& lhs, const ImVec4& rhs) { return ImVec4(lhs.x - rhs.x, lhs.y - rhs.y, lhs.z - rhs.z, lhs.w - rhs.w); }
static inline ImVec4  operator*(const ImVec4& lhs, const ImVec4& rhs) { return ImVec4(lhs.x * rhs.x, lhs.y * rhs.y, lhs.z * rhs.z, lhs.w * rhs.w); }

inline ImVec2 flooring(ImVec2 vec) {
    return { (float)(vec.x), (float)int(vec.y) };
}

inline ImVec2 flooring(float x, float y) {
    return { (float)int(x), (float)int(y) };
}

inline ImVec2 flooring(int x, int y) {
    return { (float)x, (float)y };
}


void AddText(ImFont* font, float size, bool shadow, bool outline, const ImVec2& textpos,ImColor col, std::string value, ImDrawList* drawlist = ImGui::GetBackgroundDrawList()) {

const char* ctext = value.c_str();

if(outline){
        drawlist->AddText(font, size, flooring(textpos) + ImVec2(-1, -1), ImColor(0.0f, 0.0f, 0.0f, col.Value.w * 0.75f), ctext);
            drawlist->AddText(font, size, flooring(textpos) + ImVec2(0, -1), ImColor(0.0f, 0.0f, 0.0f, col.Value.w * 0.75f), ctext);
            drawlist->AddText(font, size, flooring(textpos) + ImVec2(1, -1), ImColor(0.0f, 0.0f, 0.0f, col.Value.w * 0.75f), ctext);
            drawlist->AddText(font, size, flooring(textpos) + ImVec2(-1, 0), ImColor(0.0f, 0.0f, 0.0f, col.Value.w * 0.75f), ctext);
            drawlist->AddText(font, size, flooring(textpos) + ImVec2(1, 0), ImColor(0.0f, 0.0f, 0.0f, col.Value.w * 0.75f), ctext);
            drawlist->AddText(font, size, flooring(textpos) + ImVec2(-1, 1), ImColor(0.0f, 0.0f, 0.0f, col.Value.w * 0.75f), ctext);
            drawlist->AddText(font, size, flooring(textpos) + ImVec2(0, 1), ImColor(0.0f, 0.0f, 0.0f, col.Value.w * 0.75f), ctext);
            drawlist->AddText(font, size, flooring(textpos) + ImVec2(1, 1), ImColor(0.0f, 0.0f, 0.0f, col.Value.w * 0.75f), ctext);

}
        if (shadow) drawlist->AddText(font, size, { textpos.x + 2, textpos.y + 2 }, ImColor(5, 5, 5, (int)float(col.Value.w * 255)), ctext);
        drawlist->AddText(font, size, textpos, col, ctext);
}

struct RaycastHit {
    Vector3 Point, Normal;
    unsigned int FaceID;
    float Distance;
    Vector2 UV;
    int m_Collider;
};

