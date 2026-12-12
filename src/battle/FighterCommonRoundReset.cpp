// Common derived-fighter reset tail; the receiver is never allocated.
namespace th123 {
struct FighterRoundResetView {
    void reset_base_round();
    void reset_common_character_state();
};
#define FIELD(T,off) (*reinterpret_cast<T *>(reinterpret_cast<unsigned char *>(this)+(off)))
#define F(off) FIELD(float,off)
#define W(off) FIELD(short,off)
#define D(off) FIELD(int,off)
#define B(off) FIELD(signed char,off)
void FighterRoundResetView::reset_common_character_state()
{
    reset_base_round();
    F(0x7dc)=0;
    F(0x7e0)=0;
    W(0x7d0)=0;
    F(0x7e4)=0;
    W(0x7d2)=0;
    F(0x7e8)=0;
    W(0x7d4)=0;
    F(0x7ec)=0;
    W(0x7d6)=0;
    F(0x808)=0;
    W(0x7d8)=0;
    F(0x7fc)=0;
    B(0x7f4)=0;
    F(0x82c)=0;
    W(0x81a)=0;
    F(0x830)=0;
    W(0x81c)=0;
    F(0x7f0)=0;
    W(0x818)=0;
    W(0x81e)=0;
    F(0x4d0)=1;
    W(0x820)=0;
    W(0x822)=0;
    W(0x824)=0;
    W(0x826)=0;
    F(0x838)=0;
    W(0x828)=0;
    F(0x844)=0;
    W(0x88c)=0;
    F(0x840)=0;
    W(0x88e)=0;
    F(0x848)=0;
    W(0x524)=0;
    F(0x854)=0;
    W(0x526)=0;
    F(0x858)=0;
    B(0x7f5)=0;
    F(0x85c)=0;
    B(0x7f7)=0;
    F(0x860)=0;
    B(0x7f6)=0;
    F(0x864)=0;
    B(0x800)=0;
    B(0x801)=0;
    B(0x802)=0;
    B(0x803)=0;
    B(0x804)=0;
    D(0x4c8)=0;
    B(0x80d)=0;
    B(0x80e)=0;
    W(0x7f8)=0;
    W(0x882)=0;
    W(0x884)=0;
    W(0x886)=0;
    B(0x4c4)=0;
    W(0x82a)=0;
    B(0x52a)=0;
    D(0x810)=0;
    D(0x814)=0;
    B(0x6c4)=0;
    B(0x6c5)=0;
    B(0x6c6)=0;
    B(0x6c7)=0;
    W(0x834)=0;
    B(0x83c)=0;
    B(0x836)=0;
    W(0x84c)=0;
    W(0x84e)=0;
    W(0x850)=0;
    W(0x852)=0;
    B(0x868)=0;
    W(0x86a)=0;
    W(0x888)=0;
    W(0x88a)=0;
    B(0x880)=0;
    D(0x86c)=0;
    D(0x870)=0;
    D(0x874)=0;
    D(0x878)=0;
    W(0x87c)=0;
}
#undef FIELD
#undef F
#undef W
#undef D
#undef B
}
