// Test client for the transparent-window prototype: a striped backdrop window, a translucent "glass" window over it
// (flag 0x80000000, no border, transparent view colour) that moves for a while, and an opaque window above part of it.
#include <Application.h>
#include <Font.h>
#include <MessageRunner.h>
#include <Screen.h>
#include <View.h>
#include <Window.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
static void LogHit(const char* who, BPoint p) { FILE* f = fopen("/tmp/tt-mouse.log", "a"); if (f) { fprintf(f, "%s %d %d\n", who, (int)p.x, (int)p.y); fclose(f); } }

static const uint32 kTransparent = 0x80000000;

class BackView : public BView {
public:
	BackView(BRect r) : BView(r, "back", B_FOLLOW_ALL, B_WILL_DRAW) { SetViewColor(240, 240, 240); }
	virtual void MouseDown(BPoint p) { LogHit("backdrop", ConvertToScreen(p)); }
	virtual void Draw(BRect) {
		for (int i = 0; i < 24; i++) {
			SetHighColor((i * 53) % 256, (i * 97) % 256, 200 - i * 6, 255);
			FillRect(BRect(i * 28, 0, i * 28 + 27, Bounds().bottom));
		}
		SetHighColor(0, 0, 0);
		SetFont(be_bold_font);
		DrawString("BACKDROP  BACKDROP  BACKDROP", BPoint(20, 60));
		DrawString("BACKDROP  BACKDROP  BACKDROP", BPoint(20, 180));
		DrawString("BACKDROP  BACKDROP  BACKDROP", BPoint(20, 300));
	}
};

class GlassView : public BView {
public:
	GlassView(BRect r) : BView(r, "glass", B_FOLLOW_ALL, B_WILL_DRAW) { SetViewColor(B_TRANSPARENT_COLOR); }
	virtual void MouseDown(BPoint p) { LogHit("glass", ConvertToScreen(p)); }
	virtual void Draw(BRect) {
		SetDrawingMode(B_OP_ALPHA);
		SetBlendingMode(B_PIXEL_ALPHA, B_ALPHA_COMPOSITE);
		SetHighColor(255, 255, 255, 110);
		FillRoundRect(Bounds().InsetByCopy(4, 4), 24, 24);
		SetHighColor(0, 0, 0, 220);
		StrokeRoundRect(Bounds().InsetByCopy(4, 4), 24, 24);
		SetHighColor(0, 0, 160, 255);
		SetFont(be_bold_font);
		DrawString("GLASS: alpha 110", BPoint(24, 40));
		SetHighColor(160, 0, 0, 90);
		FillRect(BRect(24, 60, 140, 110));
	}
};

class Glass : public BWindow {
public:
	Glass(BRect r) : BWindow(r, "Glass", B_NO_BORDER_WINDOW_LOOK, B_NORMAL_WINDOW_FEEL, kTransparent | B_NOT_RESIZABLE | B_AVOID_FOCUS),
		fTicks(0), fRunner(NULL) {
		AddChild(new GlassView(Bounds()));
	}
	void StartMoving() { fRunner = new BMessageRunner(BMessenger(this), new BMessage('tick'), 60000); }
	virtual void MessageReceived(BMessage* m) {
		if (m->what == 'tick') {
			if (fTicks < 40) MoveBy(4, 2);
			else if (fTicks < 80) MoveBy(-4, -2);
			else { delete fRunner; fRunner = NULL; }
			fTicks++;
		} else BWindow::MessageReceived(m);
	}
	int fTicks; BMessageRunner* fRunner;
};

class App : public BApplication {
public:
	App() : BApplication("application/x-vnd.transtest") {}
	virtual void ReadyToRun() {
		BWindow* back = new BWindow(BRect(60, 60, 659, 459), "Backdrop", B_TITLED_WINDOW_LOOK, B_NORMAL_WINDOW_FEEL, 0);
		back->AddChild(new BackView(back->Bounds()));
		back->Show();
		snooze(300000);
		Glass* glass = new Glass(BRect(160, 140, 459, 299));
		glass->Show();
		snooze(300000);
		BWindow* cover = new BWindow(BRect(400, 250, 560, 400), "Cover", B_TITLED_WINDOW_LOOK, B_NORMAL_WINDOW_FEEL, 0);
		BView* v = new BView(cover->Bounds(), "cover", B_FOLLOW_ALL, B_WILL_DRAW);
		v->SetViewColor(30, 140, 30);
		cover->AddChild(v);
		cover->Show();
		fGlass = glass;
		fprintf(stderr, "transtest: windows shown\n");
		if (getenv("TT_MOVE") != NULL) { snooze(8000000); glass->StartMoving(); }
	}
	Glass* fGlass;
};

int main() { App app; app.Run(); return 0; }
