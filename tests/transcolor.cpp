// layer window with three known fills at alpha 128 over the plain desktop: view colour (left), B_RGBA32 bitmap in B_OP_COPY (middle),
// B_OP_ALPHA FillRect (right). Colour (200,100,50) in all three.
#include <Application.h>
#include <Bitmap.h>
#include <View.h>
#include <Window.h>
#include <string.h>
static const uint32 kTransparent = 0x80000000;
class Fill : public BView {
public:
	Fill(BRect r, bool vc) : BView(r, "fill", B_FOLLOW_NONE, B_WILL_DRAW) {
		if (vc) SetViewColor(200, 100, 50, 128); else SetViewColor(B_TRANSPARENT_COLOR);
	}
};
class Bmp : public BView {
public:
	Bmp(BRect r) : BView(r, "bmp", B_FOLLOW_NONE, B_WILL_DRAW) { SetViewColor(B_TRANSPARENT_COLOR);
		fB = new BBitmap(Bounds(), B_RGBA32);
		uint8* p = (uint8*)fB->Bits();
		for (int y = 0; y < fB->Bounds().Height() + 1; y++) for (int x = 0; x < fB->Bounds().Width() + 1; x++) {
			uint8* q = p + y * fB->BytesPerRow() + x * 4; q[0] = 50; q[1] = 100; q[2] = 200; q[3] = 128; } }
	virtual void Draw(BRect) { SetDrawingMode(B_OP_COPY); DrawBitmap(fB, BPoint(0, 0)); }
	BBitmap* fB;
};
class Alp : public BView {
public:
	Alp(BRect r) : BView(r, "alp", B_FOLLOW_NONE, B_WILL_DRAW) { SetViewColor(B_TRANSPARENT_COLOR); }
	virtual void Draw(BRect) { SetDrawingMode(B_OP_ALPHA); SetBlendingMode(B_PIXEL_ALPHA, B_ALPHA_COMPOSITE); SetHighColor(200, 100, 50, 128); FillRect(Bounds()); }
};
class W : public BWindow {
public:
	W() : BWindow(BRect(100, 100, 399, 199), "col", B_NO_BORDER_WINDOW_LOOK, B_NORMAL_WINDOW_FEEL, kTransparent | B_NOT_RESIZABLE | B_AVOID_FOCUS) {
		BView* top = new BView(Bounds(), "top", B_FOLLOW_ALL, 0); top->SetViewColor(B_TRANSPARENT_COLOR); AddChild(top);
		top->AddChild(new Fill(BRect(0, 0, 99, 99), true));
		top->AddChild(new Bmp(BRect(100, 0, 199, 99)));
		top->AddChild(new Alp(BRect(200, 0, 299, 99)));
	}
};
class A : public BApplication { public: A() : BApplication("application/x-vnd.transcolor") {} virtual void ReadyToRun() { (new W())->Show(); } };
int main() { A a; a.Run(); return 0; }
