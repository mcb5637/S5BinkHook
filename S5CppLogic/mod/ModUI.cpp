#include "ModUI.h"

#include <format>
#include <locale>

#include <shok/globals/s5_classfactory.h>
#include <shok/events/s5_events.h>
#include <shok/s5_scriptsystem.h>
#include <utility/OnScopeExit.h>

void CppLogic::Mod::UI::RegisterClasses()
{
	(*BB::CClassFactory::GlobalObj)->AddClassToFactory<AutoScrollCustomWidget>();
	(*BB::CClassFactory::GlobalObj)->AddClassToFactory<TextInputCustomWidget>();
	(*BB::CClassFactory::GlobalObj)->AddClassToFactory<FreeCamCustomWidget>();
	(*BB::CClassFactory::GlobalObj)->AddClassToFactory<MiniMapOverlayWithCallbackCustomWidget>();
}

shok::ClassId CppLogic::Mod::UI::AutoScrollCustomWidget::GetClassIdentifier() const
{
	return Identifier;
}
void* __stdcall CppLogic::Mod::UI::AutoScrollCustomWidget::CastToIdentifier(shok::ClassId id)
{
	if (id == EGUIX::ICustomWidget::Identifier)
		return static_cast<EGUIX::ICustomWidget*>(this);
	return nullptr;
}

void CppLogic::Mod::UI::AutoScrollCustomWidget::Initialize()
{
}
void CppLogic::Mod::UI::AutoScrollCustomWidget::Destroy()
{
	delete this;
}
void CppLogic::Mod::UI::AutoScrollCustomWidget::Render(EGUIX::CCustomWidget* widget, const EGUIX::Rect* screenCoords)
{
	if (PartialWidget.Color.Alpha && ElementCount > WidgetCount) {
		if (Widgets.empty())
			return;
		EGUIX::Rect texCoords = PartialWidget.TextureCoordinates;
		auto rend = shok::UIRenderer::GlobalObj();

		float childSizX = GetScrollDirection(Widgets[0]).Limit + ScrollableSpacing();
		float childSizY = GetAntiScrollDirection(Widgets[0]).Limit + ScrollableSpacing();

		EGUIX::Rect containerPos = WidgetContainer->CalcGlobalPosAndSize();
		EGUIX::Rect r = Widgets[0]->PosAndSize;

		GetAntiScrollDirection(r).Pos = GetAntiScrollDirection(containerPos).Pos + GetAntiScrollDirection(Widgets[0]).Pos;

		GetScrollDirection(r).Pos = GetScrollDirection(containerPos).Pos + ScrollableSpacing();
		GetScrollDirection(r).Limit = UIOffset() * childSizX - ScrollableSpacing();

		float texOff = (GetScrollDirection(Widgets[0]).Limit - GetScrollDirection(r).Limit) /
			GetScrollDirection(Widgets[0]).Limit * GetScrollDirection(PartialWidget.TextureCoordinates).Limit;

		GetScrollDirection(PartialWidget.TextureCoordinates).Pos += texOff;
		GetScrollDirection(PartialWidget.TextureCoordinates).Limit -= texOff;

		if (GetScrollDirection(r).Limit > 1.0f && PartialTop) {
			for (int i = 0; i < PerRowCount; ++i) {
				rend->RenderMaterial(&PartialWidget, true, &r);
				GetAntiScrollDirection(r).Pos += childSizY;
			}
		}

		PartialWidget.TextureCoordinates = texCoords;

		GetAntiScrollDirection(r).Pos = GetAntiScrollDirection(containerPos).Pos + GetAntiScrollDirection(Widgets[0]).Pos;

		GetScrollDirection(r).Pos += GetScrollDirection(r).Limit + ScrollableSpacing();
		GetScrollDirection(r).Pos += childSizX * static_cast<float>(CurrentlyVisibleRows);
		GetScrollDirection(r).Limit = GetScrollDirection(containerPos).Limit - ScrollableSpacing() * 3 - GetScrollDirection(r).Limit;
		GetScrollDirection(r).Limit -= childSizX * static_cast<float>(CurrentlyVisibleRows);

		GetScrollDirection(PartialWidget.TextureCoordinates).Limit *= GetScrollDirection(r).Limit / GetScrollDirection(Widgets[0]).Limit;

		if (GetScrollDirection(r).Limit > 1.0f && PartialBottomNum > 0) {
			for (int i = 0; i < std::min(PerRowCount, PartialBottomNum); ++i) {
				rend->RenderMaterial(&PartialWidget, true, &r);
				GetAntiScrollDirection(r).Pos += childSizY;
			}
		}

		PartialWidget.TextureCoordinates = texCoords;
	}
}
bool CppLogic::Mod::UI::AutoScrollCustomWidget::HandleEvent(EGUIX::CCustomWidget* widget, BB::CEvent* ev, BB::CEvent* evAgain)
{
	if (Widgets.empty())
		return false;
	if (ev->IsEvent(shok::InputEventIds::MouseLeave)) {
		Dragging = false;
	}
	else if (auto* me = BB::IdentifierCast<BB::CMouseEvent>(ev)) {
		if (me->IsEvent(shok::InputEventIds::MouseWheel)) {
			if (TotalRowsNeeded > RowCount) {
				Offset += -static_cast<float>(me->Delta) / 200.0f;
				Clamp();
				Update();
				return true;
			}
			return false;
		}
		else if (me->IsEvent(shok::InputEventIds::MouseButtonDown) && me->IsKey(shok::Keys::MouseLButton)) {
			if (ClickedOnSlider(me->X, me->Y)) {
				UpdateBySlider(me->X, me->Y);
				Update();
				Dragging = true;
			}
		}
		else if (me->IsEvent(shok::InputEventIds::MouseMove) && Dragging) {
			UpdateBySlider(me->X, me->Y);
			Update();
		}
		else {
			Dragging = false;
		}
	}
	return false;
}


void* CppLogic::Mod::UI::AutoScrollCustomWidget::operator new(size_t s)
{
	return shok::Malloc(s);
}
void CppLogic::Mod::UI::AutoScrollCustomWidget::operator delete(void* p) {
	shok::Free(p);
}

void CppLogic::Mod::UI::AutoScrollCustomWidget::ReInit()
{
	auto* mng = EGUIX::WidgetManager::GlobalObj();
	if (Widgets.empty()) {
		auto id = mng->GetIdByName(ScrollableName().c_str());
		if (id == shok::WidgetId::Invalid)
			return;
		auto* w = mng->GetWidgetByID(id);
		if (w == nullptr)
			return;
		w->UserVariable[0] = 0;
		Widgets.push_back(w);
		WidgetContainer = static_cast<EGUIX::CContainerWidget*>(mng->GetWidgetByID(w->MotherWidgetID)); // NOLINT(*-pro-type-static-cast-downcast)
		if (auto* m = w->GetMaterial(0)) {
			PartialWidget = *m;
		}
		else {
			PartialWidget.Color.Alpha = 0;
		}

		id = mng->GetIdByName(SliderName().c_str());
		if (id != shok::WidgetId::Invalid) {
			Slider = mng->GetWidgetByID(id);
			if (Slider) {
				SliderTravel = mng->GetWidgetByID(Slider->MotherWidgetID);
			}
		}
	}
	auto [childP, childL] = GetScrollDirection(Widgets[0]);
	auto [containerP, containerL] = GetScrollDirection(WidgetContainer);
	float childs = childL + ScrollableSpacing();
	RowCount = static_cast<int>((containerL - ScrollableSpacing()) / childs);
	if (Is2D())
	{
		auto [childPRow, childLRow] = GetAntiScrollDirection(Widgets[0]);
		auto [containerPRow, containerLRow] = GetAntiScrollDirection(WidgetContainer);
		float childsRow = childLRow + ScrollableSpacing();
		PerRowCount = static_cast<int>((containerLRow - ScrollableSpacing()) / childsRow);
	}
	else {
		PerRowCount = 1;
	}
	WidgetCount = RowCount * PerRowCount;
	TotalRowsNeeded = ElementCount / PerRowCount;
	if (ElementCount % PerRowCount != 0) // partial filled row
		++TotalRowsNeeded;
	for (size_t o = Widgets.size(); o < std::min(WidgetCount, ElementCount); ++o) {
		Widgets.push_back(WidgetContainer->CloneAsChild(Widgets[0], [o](const char* n, EGUIX::CBaseWidget* w) {
			return std::format("{}_{}", n, o);
		}, Widgets.back()));
	}
	Clamp();
	Update();
}

void CppLogic::Mod::UI::AutoScrollCustomWidget::Update()
{
	const float childSizX = GetScrollDirection(Widgets[0]).Limit + ScrollableSpacing();
	float cposX = ScrollableSpacing() + UIOffset() * childSizX;
	float limitX = GetScrollDirection(WidgetContainer).Limit;

	const float childSizY = GetAntiScrollDirection(Widgets[0]).Limit + ScrollableSpacing();
	float cposY = ScrollableSpacing();
	const float cPosYStart = cposY;
	float limitY = GetAntiScrollDirection(WidgetContainer).Limit;

	int elementNum = 0;
	int lastWid = 0;
	const auto off = static_cast<int>(std::ceil(Offset)) * PerRowCount;
	PartialTop = Offset > 0.0f;
	CurrentlyVisibleRows = Is2D() ? 1 : 0;

	for (auto* w : Widgets) {
		bool rowBump = false;
		if (Is2D() && cposY + childSizY > limitY) {
			cposX += childSizX;
			cposY = cPosYStart;
			rowBump = true;
		}
		if (elementNum >= WidgetCount ||
			elementNum + off >= ElementCount ||
			cposX + childSizX > limitX) {
			w->SetVisibility(false);
			continue;
		}
		GetScrollDirection(w).Pos = cposX;
		if (Is2D())
			GetAntiScrollDirection(w).Pos = cposY;
		else
			rowBump = true;
		w->UserVariable[0] = elementNum + off;
		w->SetVisibility(true);
		lastWid = elementNum;
		if (Is2D())
			cposY += childSizY;
		else
			cposX += childSizX;
		++elementNum;
		if (rowBump)
			++CurrentlyVisibleRows;
	}
	PartialBottomNum = ElementCount - (lastWid + off + 1);
	if (Slider) {
		if (TotalRowsNeeded > RowCount) {
			Slider->SetVisibility(true);
			GetScrollDirection(Slider).Pos = Offset / static_cast<float>(TotalRowsNeeded - RowCount) * BarLength();
		}
		else {
			Slider->SetVisibility(false);
		}
	}
}

void CppLogic::Mod::UI::AutoScrollCustomWidget::Clamp()
{
	if (Offset + static_cast<float>(RowCount) > static_cast<float>(TotalRowsNeeded))
		Offset = static_cast<float>(TotalRowsNeeded - RowCount);
	if (Offset < 0)
		Offset = 0;
}

std::pair<float, float> CppLogic::Mod::UI::AutoScrollCustomWidget::GetMaxSize() const {
	std::pair r{0.0f, 0.0f};
	for (auto* w : Widgets) {
		if (!w->IsShown)
			continue;
		r.first = std::max(r.first, w->PosAndSize.X);
		r.second = std::max(r.second, w->PosAndSize.Y);
	}
	return r;
}

void CppLogic::Mod::UI::AutoScrollCustomWidget::UpdateBySlider(int x, int y)
{
	if (Slider && TotalRowsNeeded > RowCount) {
		Offset = (GetScrollDirection(static_cast<float>(x), static_cast<float>(y)) - GetScrollDirection(SliderTravel).Pos - GetScrollDirection(Slider).Limit / 2) /
			BarLength() * static_cast<float>(TotalRowsNeeded - RowCount);
		Clamp();
	}
}

bool CppLogic::Mod::UI::AutoScrollCustomWidget::ClickedOnSlider(int x, int y) const
{
	if (Slider && TotalRowsNeeded > RowCount) {
		auto fx = static_cast<float>(x);
		auto fy = static_cast<float>(y);
		float xl = SliderTravel->PosAndSize.X;
		float xh = SliderTravel->PosAndSize.X + SliderTravel->PosAndSize.W;
		float yl = SliderTravel->PosAndSize.Y;
		float yh = SliderTravel->PosAndSize.Y + SliderTravel->PosAndSize.H;
		if (xl <= fx && fx <= xh && yl <= fy && fy <= yh) {
			return true;
		}
	}
	return false;
}

float CppLogic::Mod::UI::AutoScrollCustomWidget::UIOffset() const
{
	float m = std::fmod(Offset, 1.0f);
	if (m == 0.0f)
		return 0.0f;
	return 1.0f - m;
}
float CppLogic::Mod::UI::AutoScrollCustomWidget::BarLength() const {
	return GetScrollDirection(SliderTravel).Limit - GetScrollDirection(Slider).Limit;
}

bool CppLogic::Mod::UI::InputFocusWidget::CheckFocusEvent(BB::CEvent* ev)
{
	if (ev->IsEvent(shok::InputEventIds::ClearFocus)) {
		Active = false;
		return true;
	}
	return false;
}
void CppLogic::Mod::UI::InputFocusWidget::GetFocus()
{
	if (!Enabled)
		return;
	BB::CEvent ev{ shok::InputEventIds::ClearFocus };
	EGUIX::WidgetLoader::GlobalObj()->RootWid->HandleEvent(&ev, &ev);
	Active = true;
}
void CppLogic::Mod::UI::InputFocusWidget::ClearFocus()
{
	Active = false;
}
bool CppLogic::Mod::UI::InputFocusWidget::HasFocus() const
{
	return Active;
}

bool CppLogic::Mod::UI::InputFocusWidget::IsEnabled() const {
	return Enabled;
}

void CppLogic::Mod::UI::InputFocusWidget::SetEnabled(bool e) {
	Enabled = e;
	if (!Enabled)
		Active = false;
}


shok::ClassId __stdcall CppLogic::Mod::UI::TextInputCustomWidget::GetClassIdentifier() const
{
	return Identifier;
}

void* __stdcall CppLogic::Mod::UI::TextInputCustomWidget::CastToIdentifier(shok::ClassId id)
{
	if (id == EGUIX::ICustomWidget::Identifier)
		return static_cast<EGUIX::ICustomWidget*>(this);
	return nullptr;
}

void CppLogic::Mod::UI::TextInputCustomWidget::Initialize()
{
	const char* f = R"(Data\Menu\Fonts\standard10.met)";
	if (FontName().size() > 0)
		f = FontName().c_str();
	Font.LoadFont(f);
	RefreshDisplayText();
}

void CppLogic::Mod::UI::TextInputCustomWidget::Destroy()
{
	delete this;
}

void CppLogic::Mod::UI::TextInputCustomWidget::Render(EGUIX::CCustomWidget* widget, const EGUIX::Rect* screenCoords)
{
	auto rend = shok::UIRenderer::GlobalObj();
	EGUIX::Color col{ BackgroundColor() };
	if (col.Alpha > 0) {
		EGUIX::CMaterial m{};
		m.Color = col;
		rend->RenderMaterial(&m, true, screenCoords);
	}
	col = EGUIX::Color{ TextColor() };
	if (col.Alpha == 0) {
		col = EGUIX::Color{};
	}
	EGUIX::Color cursor;
	if (!HasFocus()) {
		cursor = {0,0,0,0};
	}
	else if (!(static_cast<int>(shok::GetCurrentTimeFloat() * 3.0f) & 1)) {
		cursor = EGUIX::Color{ BlinkColor() };
		if (cursor.Alpha == 0) {
			cursor.Red = 100;
			cursor.Green = 100;
			cursor.Blue = 100;
			cursor.Alpha = 255;
		}
	}
	else {
		cursor = col;
	}
	{
		float x = screenCoords->X;
		float y = screenCoords->Y;
		float end = screenCoords->X + screenCoords->W;
		rend->RenderTextExt(CurrentTextDisplay.c_str(), Font.FontID, true, x, y, end, &col, 1, nullptr,
			&cursor, HasFlag(Flag::Centered) ? shok::UIRenderer::TextAlignment::Center : shok::UIRenderer::TextAlignment::Left);
	}
}

bool CppLogic::Mod::UI::TextInputCustomWidget::HandleEvent(EGUIX::CCustomWidget* widget, BB::CEvent* ev, BB::CEvent* evAgain)
{
	auto hadFocus = HasFocus();
	if (CheckFocusEvent(ev)) {
		if (hadFocus) {
			EGUIX::WidgetLoader::KeyStrokeLuaCallback();
			CallFunc(EventFunc(), Event::Confirm);
		}
		return false;
	}
	if (ev->IsEvent(shok::InputEventIds::MouseButtonUp)) {
		if (auto* me = BB::IdentifierCast<BB::CMouseEvent>(ev)) {
			if (me->IsKey(shok::Keys::MouseLButton)) {
				GetFocus();
				EGUIX::WidgetLoader::KeyStrokeLuaCallback();
				return true;
			}
		}
	}
	else if (ev->IsEvent(shok::InputEventIds::MouseButtonDown)) { // NOLINT(*-branch-clone)
		return true;
	}
	else if (ev->IsEvent(shok::InputEventIds::MouseWheel) && ScrollDelta() != 0 && IsEnabled()) {
		if (auto* me = BB::IdentifierCast<BB::CMouseEvent>(ev)) {
			std::string r{};
			bool changed = false;
			if (Mode() == Modes::Int || Mode() == Modes::UInt) {
				int i = 0;
				std::from_chars(CurrentTextRaw.data(), CurrentTextRaw.data() + CurrentTextRaw.size(), i);
				i += me->Delta > 0 ? ScrollDelta() : -ScrollDelta();
				if (Mode() == Modes::UInt) {
					i = std::max(0, i);
				}
				r = std::format("{}", i);
				changed = true;
			}
			else if (Mode() == Modes::Double || Mode() == Modes::UDouble) {
				double i = 0;
				std::from_chars(CurrentTextRaw.data(), CurrentTextRaw.data() + CurrentTextRaw.size(), i);
				i += me->Delta > 0 ? ScrollDelta() : -ScrollDelta();
				if (Mode() == Modes::UDouble) {
					i = std::max(0.0, i);
				}
				r = std::format("{}", i);
				changed = true;
			}
			if (changed) {
				if (HasFlag(Flag::Validate)) {
					if (!CallFunc(EventFunc(), Event::Validate, r)) {
						return true;
					}
				}
				CurrentTextRaw = r;
				CurrentPos = std::min(CurrentPos, CurrentTextRaw.size());
				RefreshDisplayText();
				
				if (!HasFocus()) {
					CallFunc(EventFunc(), Event::Confirm);
				}
			}
		}
		return true;
	}
	else if (!HasFocus()) {
		return false;
	}
	else if (ev->IsEvent(shok::InputEventIds::WidgetHide)) {
		EGUIX::WidgetLoader::KeyStrokeLuaCallback();
		CallFunc(EventFunc(), Event::Confirm);
		ClearFocus();
	}
	else if (ev->IsEvent(shok::InputEventIds::KeyDown)) {
		if (auto* me = BB::IdentifierCast<BB::CKeyEvent>(ev)) {
			if (me->IsKey(shok::Keys::Back)) {
				auto s = CurrentTextRaw.size();
				if (s > 0 && CurrentPos > 0) {
					CurrentTextRaw.erase(CurrentPos-1, 1);
					--CurrentPos;
					RefreshDisplayText();
					EGUIX::WidgetLoader::KeyStrokeLuaCallback();
				}
			}
			else if (me->IsKey(shok::Keys::Escape)) {
				ClearFocus();
				EGUIX::WidgetLoader::KeyStrokeLuaCallback();
				if (HasFlag(Flag::Cancel))
					CallFunc(EventFunc(), Event::Cancel);
			}
			else if (me->IsKey(shok::Keys::Left)) {
				if (CurrentPos > 0)
					--CurrentPos;
				RefreshDisplayText();
				EGUIX::WidgetLoader::KeyStrokeLuaCallback();
			}
			else if (me->IsKey(shok::Keys::Right)) {
				if (CurrentPos < CurrentTextRaw.size())
					++CurrentPos;
				RefreshDisplayText();
				EGUIX::WidgetLoader::KeyStrokeLuaCallback();
			}
			else if (me->IsKey(shok::Keys::Enter)) {
				EGUIX::WidgetLoader::KeyStrokeLuaCallback();
				CallFunc(EventFunc(), Event::Confirm);
			}
			else if (me->KeyData == (shok::Keys::V | shok::Keys::ModifierControl)) {
				TryPaste();
			}
			else if (me->KeyData == (shok::Keys::C | shok::Keys::ModifierControl)) {
				TryCopy();
				EGUIX::WidgetLoader::KeyStrokeLuaCallback();
			}
			else if (me->KeyData == (shok::Keys::X | shok::Keys::ModifierControl)) {
				TryCopy();
				CurrentTextRaw = "";
				CurrentPos = 0;
				RefreshDisplayText();
				EGUIX::WidgetLoader::KeyStrokeLuaCallback();
			}
		}
		return true;
	}
	else if (ev->IsEvent(shok::InputEventIds::KeyUp)) {
		return true;
	}
	else if (ev->IsEvent(shok::InputEventIds::KeyPressed)) {
		if (IgnoreNextChar) {
			IgnoreNextChar = false;
			return true;
		}
		if (auto* me = BB::IdentifierCast<BB::CKeyPressEvent>(ev)) {
			char c = static_cast<char>(me->KeyChar);
			if ((Mode() == Modes::Double || Mode() == Modes::UDouble) && c == ',')
				c = '.';
			if (CharValid(c)) {
				CurrentTextRaw.insert(CurrentPos, 1, c);
				if (Validate()) {
					++CurrentPos;
					RefreshDisplayText();
					EGUIX::WidgetLoader::KeyStrokeLuaCallback();
				}
				else {
					CurrentTextRaw.erase(CurrentTextRaw.begin() + static_cast<int>(CurrentPos));
				}
			}
		}
		return true;
	}
	return false;
}

void* CppLogic::Mod::UI::TextInputCustomWidget::operator new(size_t s)
{
	return shok::Malloc(s);
}

void CppLogic::Mod::UI::TextInputCustomWidget::operator delete(void* p)
{
	shok::Free(p);
}

bool CppLogic::Mod::UI::TextInputCustomWidget::CharValid(char c) const
{
	static std::locale l("C");
	if (Mode() == Modes::Int) {
		return std::isdigit(c, l) || (c == '-' && NegativeNumberValid());
	}
	if (Mode() == Modes::UInt) {
		return std::isdigit(c, l);
	}
	if (Mode() == Modes::Double) {
		return std::isdigit(c, l) || (c == '-' && NegativeNumberValid()) || (c == '.' && CurrentTextRaw.find('.') == std::string::npos);
	}
	if (Mode() == Modes::UDouble) {
		return std::isdigit(c, l) || (c == '.' && CurrentTextRaw.find('.') == std::string::npos);
	}
	if (c == '@')
		return false;
	static std::string_view valids{ reinterpret_cast<const char*>(0x780A84) };
	return std::isalnum(c, l)
		|| valids.find(c) != std::string::npos;
}

bool CppLogic::Mod::UI::TextInputCustomWidget::NegativeNumberValid() const
{
	if (CurrentTextRaw.empty())
		return true;
	if (CurrentPos == 0 && CurrentTextRaw[0] != '-')
		return true;
	return false;
}

void CppLogic::Mod::UI::TextInputCustomWidget::RefreshDisplayText()
{
	CurrentTextDisplay.clear();
	if (Mode() == Modes::Password) {
		CurrentTextDisplay.append(CurrentTextRaw.length(), '*');
		CurrentTextDisplay.insert(CurrentPos, CursorCmd);
		return;
	}
	CurrentTextDisplay= ClearTextOutput(true);
}

std::string CppLogic::Mod::UI::TextInputCustomWidget::ClearTextOutput(bool cursor) const
{
	std::string r{};
	size_t i = 0, j = 0;
	std::optional<size_t> pos = std::nullopt;
	for (char cr : CurrentTextRaw) {
		if (i == CurrentPos) {
			pos = j;
			if (cursor)
				r.append(CursorCmd);
		}
		auto c = static_cast<unsigned char>(cr);
		if (c > 0x7F) {
			r.append(1, static_cast<char>((c >> 6) | 0xC0));
			c = static_cast<char>(c & 0x3F | 0x80);
			++j;
		}
		r.append(1, static_cast<char>(c));
		++i;
		++j;
	}
	if (!pos.has_value()) {
		if (cursor)
			r.append(CursorCmd);
	}
	return r;
}

bool CppLogic::Mod::UI::TextInputCustomWidget::CallFunc(std::string_view funcname, Event ev, std::optional<std::string_view> txt)
{
	if (funcname.empty())
		return true;
	lua::State L{ *EScr::GetCurrentLuaState() };
	int t = L.GetTop();
	std::string s = std::format("#return {}", funcname);
	bool r = false;
	try {
		L.DoStringT(std::string_view(s).substr(1), s.c_str());
		if (L.IsFunction(-1)) {
			if (txt.has_value()) {
				L.Push(*txt);
			}
			else {
				const auto str = ClearTextOutput();
				L.Push(str);
			}
			L.Push(static_cast<int>(WidgetId));
			L.Push(static_cast<int>(ev));
			L.PCall(3, 1);
			r = L.ToBoolean(-1);
			L.Pop(1);
		}
	}
	catch (const lua::LuaException&) {}
	L.SetTop(t);
	return r;
}

void CppLogic::Mod::UI::TextInputCustomWidget::TryPaste()
{
	if (!IsClipboardFormatAvailable(CF_TEXT))
		return;
	if (!OpenClipboard(*shok::MainWindowHandle))
		return;
	OnScopeExit ex{ CloseClipboard };
	auto hglb = GetClipboardData(CF_TEXT);
	if (hglb != nullptr) {
		auto lptstr = GlobalLock(hglb);
		OnScopeExit ex2{ GlobalUnlock, hglb };
		if (lptstr == nullptr)
			return;
		std::string_view ins{ reinterpret_cast<const char*>(lptstr) };
		if (ins.empty())
			return;
		for (char c : ins) {
			if (!CharValid(c))
				return;
		}
		std::string old = std::move(CurrentTextRaw);
		CurrentTextRaw = "";
		CurrentTextRaw.reserve(old.length() + ins.length());
		CurrentTextRaw = std::string_view(old).substr(0, CurrentPos);
		CurrentTextRaw.append(ins);
		CurrentTextRaw.append(std::string_view(old).substr(CurrentPos));
		if (Validate()) {
			CurrentPos += ins.length();
			RefreshDisplayText();
			EGUIX::WidgetLoader::KeyStrokeLuaCallback();
		}
		else {
			CurrentTextRaw = std::move(old);
		}
	}
}

bool CppLogic::Mod::UI::TextInputCustomWidget::Validate()
{
	auto parse = [](std::string_view v, auto& o) {
		std::from_chars_result r = std::from_chars(v.data(), v.data() + v.size(), o);
		return r.ec == std::errc() && r.ptr == v.data() + v.size();
	};
	if (Mode() == Modes::Int) {
		int32_t out;
		if (!parse(CurrentTextRaw, out))
			return false;
	}
	else if (Mode() == Modes::UInt) {
		uint32_t out;
		if (!parse(CurrentTextRaw, out))
			return false;
	}
	else if (Mode() == Modes::Double || Mode() == Modes::UDouble) {
		double out;
		if (!parse(CurrentTextRaw, out))
			return false;
		if (std::isinf(out) || std::isnan(out))
			return false;
		if (Mode() == Modes::UDouble && out < 0.0)
			return false;
	}
	if (HasFlag(Flag::Validate)) {
		if (!CallFunc(EventFunc(), Event::Validate)) {
			return false;
		}
	}
	return true;
}

void CppLogic::Mod::UI::TextInputCustomWidget::TryCopy() const
{
	if (!OpenClipboard(*shok::MainWindowHandle))
		return;
	OnScopeExit ex{ CloseClipboard };
	EmptyClipboard();
	auto mem = GlobalAlloc(GMEM_MOVEABLE, (CurrentTextRaw.size() + 1) * sizeof(char));
	if (mem == nullptr)
		return;
	OnScopeExit ex3{ GlobalFree, mem };
	{
		void* p = GlobalLock(mem);
		OnScopeExit ex2{ GlobalUnlock, mem };
		if (p == nullptr)
			return;
		memcpy(p, CurrentTextRaw.c_str(), CurrentTextRaw.size() + 1);
	}
	if (SetClipboardData(CF_TEXT, mem) == mem)
		ex3.Defuse(); // clipbord has taken ownership, will free it when no longer in use
}

shok::ClassId __stdcall CppLogic::Mod::UI::FreeCamCustomWidget::GetClassIdentifier() const
{
	return Identifier;
}

void* __stdcall CppLogic::Mod::UI::FreeCamCustomWidget::CastToIdentifier(shok::ClassId id)
{
	if (id == EGUIX::ICustomWidget::Identifier)
		return static_cast<EGUIX::ICustomWidget*>(this);
	return nullptr;
}

void CppLogic::Mod::UI::FreeCamCustomWidget::Initialize()
{
}

void CppLogic::Mod::UI::FreeCamCustomWidget::Destroy()
{
	delete this;
}

void CppLogic::Mod::UI::FreeCamCustomWidget::Render(EGUIX::CCustomWidget* widget, const EGUIX::Rect* screenCoords)
{
	float tick = shok::GetCurrentTimeFloat();
	if (tick > LastTick) {
		LastTick = tick + 0.05f;

		auto* cam = static_cast<ERwTools::CRwCameraHandler*>(*ERwTools::CRwCameraHandler::GlobalObj); // NOLINT(*-pro-type-static-cast-downcast)

		if (Status == MouseStatus::None) {
			shok::Position p{ cam->CameraInfo.LookAtX, cam->CameraInfo.LookAtY };
			bool writeback = false;

			if (RotateRight) {
				cam->HorizontalAngle -= static_cast<float>(CurrentSensitivity(widget)) * 0.25f;
			}
			if (RotateLeft) {
				cam->HorizontalAngle += static_cast<float>(CurrentSensitivity(widget)) * 0.25f;
			}
			if (RotateUp) {
				cam->VerticalAngle -= static_cast<float>(CurrentSensitivity(widget)) * 0.25f;
			}
			if (RotateDown) {
				cam->VerticalAngle += static_cast<float>(CurrentSensitivity(widget)) * 0.25f;
			}
			ClampCamera(cam);
			shok::Position move{ static_cast<float>(CurrentSensitivity(widget) * 10), 0.0f };

			if (Forward) {
				p += move.Rotate(CppLogic::DegreesToRadians(cam->HorizontalAngle + 90.0f));
				writeback = true;
			}
			if (Backward) {
				p += move.Rotate(CppLogic::DegreesToRadians(cam->HorizontalAngle - 90.0f));
				writeback = true;
			}
			if (Right) {
				p += move.Rotate(CppLogic::DegreesToRadians(cam->HorizontalAngle));
				writeback = true;
			}
			if (Left) {
				p += move.Rotate(CppLogic::DegreesToRadians(cam->HorizontalAngle + 180.0f));
				writeback = true;
			}

			if (Up) {
				cam->CameraInfo.LookAtZ += move.X;
			}
			if (Down) {
				cam->CameraInfo.LookAtZ -= move.X;
			}

			if (writeback) {
				cam->CameraInfo.LookAtX = p.X;
				cam->CameraInfo.LookAtY = p.Y;
				ClampLookAt(cam);
			}
		}
		else {
			cam->VerticalAngle += MouseInverted(widget) * std::min(std::max(static_cast<float>(MouseStartY - MouseY) / 20 * 8, -1.0f), 1.0f);
			cam->HorizontalAngle += MouseInverted(widget) * std::min(std::max(static_cast<float>(MouseX - MouseStartX) / 20 * 8, -1.0f), 1.0f);
			ClampCamera(cam);

			float d = 0.0f;
			if (Status == MouseStatus::Forward)
				d = 1.0f;
			else if (Status == MouseStatus::Backward)
				d = -1.0f;

			if (d != 0.0f) {
				d *= static_cast<float>(CurrentSensitivity(widget) * 10);

				float pitch = CppLogic::DegreesToRadians(cam->VerticalAngle);
				float yaw = CppLogic::DegreesToRadians(cam->HorizontalAngle);

				float dz = -(d * std::sin(pitch));
				float dxy = (d * std::cos(pitch));
				float dx = -(dxy * std::sin(yaw));
				float dy = (dxy * std::cos(yaw));

				cam->CameraInfo.LookAtX += dx;
				cam->CameraInfo.LookAtY += dy;
				cam->CameraInfo.LookAtZ += dz;
				ClampLookAt(cam);
			}
		}
	}
	if (Status != MouseStatus::None) {
		EGUIX::Color c{};
		shok::UIRenderer::GlobalObj()->RenderLine(&c, true, static_cast<float>(MouseStartX), static_cast<float>(MouseStartY), static_cast<float>(MouseX), static_cast<float>(MouseY));
	}
}

bool CppLogic::Mod::UI::FreeCamCustomWidget::HandleEvent(EGUIX::CCustomWidget* widget, BB::CEvent* ev, BB::CEvent* evAgain)
{
	if (CheckFocusEvent(ev))
		return false;
	if (ev->IsEvent(shok::InputEventIds::WidgetShow)) {
		if (CurrentSensitivity(widget) == 0) {
			CurrentSensitivity(widget) = DefaultScrollSpeed();
		}
		return false;
	}
	else if (ev->IsEvent(shok::InputEventIds::MouseButtonUp)) {
		if (auto* me = BB::IdentifierCast<BB::CMouseEvent>(ev)) {
			if (!HasFocus()) {
				if (me->IsKey(shok::Keys::MouseLButton)) {
					GetFocus();
					EGUIX::WidgetLoader::KeyStrokeLuaCallback();
				}
			}
			else {
				Status = MouseStatus::None;
			}
			return true;
		}
	}
	else if (ev->IsEvent(shok::InputEventIds::MouseButtonDown)) {
		if (Status == MouseStatus::None && HasFocus()) {
			if (auto* me = BB::IdentifierCast<BB::CMouseEvent>(ev)) {
				if (me->IsKey(shok::Keys::MouseLButton)) {
					Status = MouseStatus::Forward;
					MouseX = me->X;
					MouseY = me->Y;
					MouseStartX = me->X;
					MouseStartY = me->Y;
				}
				else if (me->IsKey(shok::Keys::MouseRButton)) {
					Status = MouseStatus::Backward;
					MouseX = me->X;
					MouseY = me->Y;
					MouseStartX = me->X;
					MouseStartY = me->Y;
				}
				else if (me->IsKey(shok::Keys::MouseMButton)) {
					Status = MouseStatus::Rotate;
					MouseX = me->X;
					MouseY = me->Y;
					MouseStartX = me->X;
					MouseStartY = me->Y;
				}
			}
		}
		return true;
	}
	else if (!HasFocus()) {
		Forward = false;
		Backward = false;
		Left = false;
		Right = false;
		RotateLeft = false;
		RotateRight = false;
		Up = false;
		Down = false;
		RotateUp = false;
		RotateDown = false;
		Status = MouseStatus::None;
		return false;
	}
	else if (ev->IsEvent(shok::InputEventIds::MouseWheel)) {
		if (auto* me = BB::IdentifierCast<BB::CMouseEvent>(ev)) {
			CurrentSensitivity(widget) = std::max(0, CurrentSensitivity(widget) + (me->Delta > 0 ? 5 : -5));
		}
		return true;
	}
	else if (ev->IsEvent(shok::InputEventIds::MouseMove) && Status != MouseStatus::None) {
		if (auto* me = BB::IdentifierCast<BB::CMouseEvent>(ev)) {
			MouseX = me->X;
			MouseY = me->Y;
		}
		return false;
	}
	else if (ev->IsEvent(shok::InputEventIds::KeyDown)) {
		if (auto* ev2 = BB::IdentifierCast<BB::CKeyEvent>(ev)) {
			if (ev2->IsKey(shok::Keys::W)) {
				Forward = true;
				return true;
			}
			else if (ev2->IsKey(shok::Keys::S)) {
				Backward = true;
				return true;
			}
			else if (ev2->IsKey(shok::Keys::A)) {
				Left = true;
				return true;
			}
			else if (ev2->IsKey(shok::Keys::D)) {
				Right = true;
				return true;
			}
			else if (ev2->IsKey(shok::Keys::Q)) {
				RotateLeft = true;
				return true;
			}
			else if (ev2->IsKey(shok::Keys::E)) {
				RotateRight = true;
				return true;
			}
			else if (ev2->IsKey(shok::Keys::R)) {
				Up = true;
				return true;
			}
			else if (ev2->IsKey(shok::Keys::F)) {
				Down = true;
				return true;
			}
			else if (ev2->IsKey(shok::Keys::T)) {
				RotateUp = true;
				return true;
			}
			else if (ev2->IsKey(shok::Keys::G)) {
				RotateDown = true;
				return true;
			}
		}
	}
	else if (ev->IsEvent(shok::InputEventIds::KeyUp)) {
		if (auto* ev2 = BB::IdentifierCast<BB::CKeyEvent>(ev)) {
			if (ev2->IsKey(shok::Keys::W)) {
				Forward = false;
				return true;
			}
			else if (ev2->IsKey(shok::Keys::S)) {
				Backward = false;
				return true;
			}
			else if (ev2->IsKey(shok::Keys::A)) {
				Left = false;
				return true;
			}
			else if (ev2->IsKey(shok::Keys::D)) {
				Right = false;
				return true;
			}
			else if (ev2->IsKey(shok::Keys::Q)) {
				RotateLeft = false;
				return true;
			}
			else if (ev2->IsKey(shok::Keys::E)) {
				RotateRight = false;
				return true;
			}
			else if (ev2->IsKey(shok::Keys::R)) {
				Up = false;
				return true;
			}
			else if (ev2->IsKey(shok::Keys::F)) {
				Down = false;
				return true;
			}
			else if (ev2->IsKey(shok::Keys::T)) {
				RotateUp = false;
				return true;
			}
			else if (ev2->IsKey(shok::Keys::G)) {
				RotateDown = false;
				return true;
			}
		}
	}
	return false;
}

void* CppLogic::Mod::UI::FreeCamCustomWidget::operator new(size_t s)
{
	return shok::Malloc(s);
}

void CppLogic::Mod::UI::FreeCamCustomWidget::operator delete(void* p)
{
	shok::Free(p);
}

void CppLogic::Mod::UI::FreeCamCustomWidget::ClampCamera(ERwTools::CRwCameraHandler* cam)
{
	if (cam->VerticalAngle > 90.0f)
		cam->VerticalAngle = 90.0f;
	if (cam->VerticalAngle < -90.0f)
		cam->VerticalAngle = -90.0f;
	while (cam->HorizontalAngle < -180.0f)
		cam->HorizontalAngle += 360.0f;
	while (cam->HorizontalAngle >= 180.0f)
		cam->HorizontalAngle -= 360.0f;
}
void CppLogic::Mod::UI::FreeCamCustomWidget::ClampLookAt(ERwTools::CRwCameraHandler* cam)
{
	if (cam->CameraInfo.LookAtX < 0.0f)
		cam->CameraInfo.LookAtX = 0.0f;
	if (cam->CameraInfo.LookAtY < 0.0f)
		cam->CameraInfo.LookAtY = 0.0f;
	auto p = (*EGL::CGLEGameLogic::GlobalObj)->Landscape->GetMapSize();
	if (cam->CameraInfo.LookAtX > p.X)
		cam->CameraInfo.LookAtX = p.X;
	if (cam->CameraInfo.LookAtY > p.Y)
		cam->CameraInfo.LookAtY = p.Y;
}

shok::ClassId __stdcall CppLogic::Mod::UI::MiniMapOverlayWithCallbackCustomWidget::GetClassIdentifier() const
{
	return Identifier;
}

void* CppLogic::Mod::UI::MiniMapOverlayWithCallbackCustomWidget::operator new(size_t s)
{
	return shok::Malloc(s);
}

void CppLogic::Mod::UI::MiniMapOverlayWithCallbackCustomWidget::operator delete(void* p)
{
	shok::Free(p);
}

bool CppLogic::Mod::UI::MiniMapOverlayWithCallbackCustomWidget::HandleEvent(EGUIX::CCustomWidget* widget, BB::CEvent* evLocalCoords, BB::CEvent* evUnmodified)
{
	if (auto* mev = BB::IdentifierCast<BB::CMouseEvent>(evLocalCoords))
	{
		if (FuncName().size() > 0 && mev->IsEvent(shok::InputEventIds::MouseButtonDown))
		{
			auto pos = MapPosFromMouseEvent(widget, evLocalCoords);
			if (pos.has_value())
			{
				luaext::State L{ *EScr::GetCurrentLuaState() };
				int t = L.GetTop();
				std::string s = std::format("#return {}", static_cast<std::string_view>(FuncName()));
				bool r = false;
				try {
					L.DoStringT(std::string_view(s).substr(1), s.c_str());
					if (L.IsFunction(-1)) {
						L.Push(widget->WidgetID);
						L.Push(*pos);
						L.Push(mev->KeyData & shok::Keys::MaskCode);
						L.Push((mev->KeyData & shok::Keys::ModifierShift) != shok::Keys::None);
						L.Push((mev->KeyData & shok::Keys::ModifierControl) != shok::Keys::None);
						L.Push((mev->KeyData & shok::Keys::ModifierAlt) != shok::Keys::None);
						L.PCall(6, 1);
						r = L.ToBoolean(-1);
						L.Pop(1);
					}
				}
				catch (const lua::LuaException&) {}
				L.SetTop(t);
				if (r)
					return true;
			}
		}
	}
	return GGUI::CMiniMapOverlayCustomWidget::HandleEvent(widget, evLocalCoords, evUnmodified);
}
