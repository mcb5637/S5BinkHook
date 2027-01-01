#pragma once
#include <shok/s5_forwardDecls.h>
#include <shok/s5_baseDefs.h>
#include <shok/ui/s5_widget.h>
#include <utility/EnumIdManagerMagic.h>

#include <mod/mod.h>


namespace CppLogic::Mod::UI {
	void RegisterClasses();

	class AutoScrollCustomWidget : public BB::IObject, public EGUIX::ICustomWidget {
	public:
		enum class ScrollMode : int {
			Vertical = 0,
			Horizontal = 1,
			Vertical2D = 2,
		};

		[[nodiscard]] virtual shok::ClassId __stdcall GetClassIdentifier() const override;
		virtual void* __stdcall CastToIdentifier(shok::ClassId id) override;

		virtual void Initialize() override;
		virtual void Destroy() override;
		virtual void Render(EGUIX::CCustomWidget* widget, const EGUIX::Rect* screenCoords) override;
		virtual bool HandleEvent(EGUIX::CCustomWidget* widget, BB::CEvent* ev, BB::CEvent* evAgain) override;

		float Offset = 0;
		int ElementCount = 0;
		int WidgetCount = 0;
		int PerRowCount = 0;
		int TotalRowsNeeded = 0;
		int RowCount = 0;
		int CurrentlyVisibleRows = 0;
		std::vector<EGUIX::CBaseWidget*> Widgets;
		EGUIX::CBaseWidget* Slider = nullptr, * SliderTravel = nullptr;
		EGUIX::CContainerWidget* WidgetContainer = nullptr;
		bool Dragging = false;
		bool PartialTop = false;
		int PartialBottomNum = 0;
		EGUIX::CMaterial PartialWidget;

		static constexpr shok::ClassId Identifier = static_cast<shok::ClassId>(0x100C);
		static constexpr BB::SerializationData* SerializationData = nullptr;

		void* operator new(size_t s);
		void operator delete(void* p);

		void ReInit();
		void Update();
		void Clamp();
		[[nodiscard]] std::pair<float, float> GetMaxSize() const;

		[[nodiscard]] inline const shok::String& SliderName() const {
			return StringUserVariable[0];
		}
		[[nodiscard]] inline const shok::String& ScrollableName() const {
			return StringUserVariable[1];
		}
		[[nodiscard]] inline float ScrollableSpacing() const {
			return static_cast<float>(IntegerUserVariable0);
		}
		[[nodiscard]] inline ScrollMode GetScrollMode() const {
			return static_cast<ScrollMode>(IntegerUserVariable1);
		}
		struct PosAndLimit {
			float& Pos;
			float& Limit;
		};
		[[nodiscard]] inline PosAndLimit GetScrollDirection(EGUIX::Rect& r) const {
			if (GetScrollMode() == ScrollMode::Horizontal)
				return {r.X, r.W};
			return {r.Y, r.H};
		}
		[[nodiscard]] inline PosAndLimit GetScrollDirection(EGUIX::CBaseWidget* r) const {
			return GetScrollDirection(r->PosAndSize);
		}
		[[nodiscard]] inline bool Is2D() const {
			return GetScrollMode() == ScrollMode::Vertical2D;
		}
		[[nodiscard]] inline PosAndLimit GetAntiScrollDirection(EGUIX::Rect& r) const {
			if (GetScrollMode() == ScrollMode::Horizontal)
				return {r.Y, r.H};
			return {r.X, r.W};
		}
		[[nodiscard]] inline PosAndLimit GetAntiScrollDirection(EGUIX::CBaseWidget* w) const {
			return GetAntiScrollDirection(w->PosAndSize);
		}
		[[nodiscard]] inline float GetScrollDirection(float x, float y) const {
			if (GetScrollMode() == ScrollMode::Horizontal)
				return x;
			return y;
		}
	private:
		void UpdateBySlider(int x, int y);
		[[nodiscard]] bool ClickedOnSlider(int x, int y) const;
		[[nodiscard]] float UIOffset() const;
		[[nodiscard]] float BarLength() const;
	};

	class InputFocusWidget {
		bool Active = false;
		bool Enabled = true;
	protected:

		bool CheckFocusEvent(BB::CEvent* ev);

	public:
		void GetFocus();
		void ClearFocus();
		[[nodiscard]] bool HasFocus() const;
		[[nodiscard]] bool IsEnabled() const;
		void SetEnabled(bool e);
	};

	class TextInputCustomWidget : public BB::IObject, public EGUIX::ICustomWidget, public InputFocusWidget {
		static constexpr std::string_view CursorCmd = "@cursor|";

	public:
		enum class Event : int {
			Confirm = 0,
			Cancel = 1,
			Validate = 2,
		};
		enum class Flag : int {
			Cancel = 1,
			Validate = 2,
			Centered = 4,
		};
		enum class Modes : int {
			Normal = 0,
			Password = 1,
			Int = 2,
			Double = 3,
			UInt = 4,
			UDouble = 5,
		};
		[[nodiscard]] virtual shok::ClassId __stdcall GetClassIdentifier() const override;
		virtual void* __stdcall CastToIdentifier(shok::ClassId id) override;

		virtual void Initialize() override;
		virtual void Destroy() override;
		virtual void Render(EGUIX::CCustomWidget* widget, const EGUIX::Rect* screenCoords) override;
		virtual bool HandleEvent(EGUIX::CCustomWidget* widget, BB::CEvent* ev, BB::CEvent* evAgain) override;

		static constexpr shok::ClassId Identifier = static_cast<shok::ClassId>(0x100E);
		static constexpr BB::SerializationData* SerializationData = nullptr;

		void* operator new(size_t s);
		void operator delete(void* p);

		std::string CurrentTextRaw;
		std::string CurrentTextDisplay;
		EGUIX::CFontIDHandler Font;
		size_t CurrentPos = 0;
		bool IgnoreNextChar = false;

		[[nodiscard]] std::string ClearTextOutput(bool cursor = false) const;
		void RefreshDisplayText();

		inline shok::String& EventFunc() {
			return StringUserVariable[0];
		}
		[[nodiscard]] inline const shok::String& FontName() const {
			return StringUserVariable[1];
		}
		[[nodiscard]] inline Modes Mode() const {
			return static_cast<Modes>(IntegerUserVariable0);
		}
		[[nodiscard]] inline Flag Flags() const {
			return static_cast<Flag>(IntegerUserVariable1);
		}
		[[nodiscard]] inline bool HasFlag(Flag f) const {
			return static_cast<int>(Flags()) & static_cast<int>(f);
		}
		[[nodiscard]] inline shok::Color TextColor() const {
			return std::bit_cast<shok::Color>(IntegerUserVariable2);
		}
		[[nodiscard]] inline shok::Color BlinkColor() const {
			return std::bit_cast<shok::Color>(IntegerUserVariable3);
		}
		[[nodiscard]] inline shok::Color BackgroundColor() const {
			return std::bit_cast<shok::Color>(IntegerUserVariable4);
		}
		[[nodiscard]] inline int ScrollDelta() const {
			return IntegerUserVariable5;
		}
	private:
		[[nodiscard]] bool CharValid(char c) const;
		[[nodiscard]] bool NegativeNumberValid() const;
		bool CallFunc(std::string_view funcname, Event ev, std::optional<std::string_view> txt = std::nullopt);
		void TryPaste();
		bool Validate();
		void TryCopy() const;
	};

	class FreeCamCustomWidget : public BB::IObject, public EGUIX::ICustomWidget, public InputFocusWidget {
		enum class MouseStatus : uint8_t {
			None,
			Forward,
			Backward,
			Rotate,
		};

	public:
		[[nodiscard]] virtual shok::ClassId __stdcall GetClassIdentifier() const override;
		virtual void* __stdcall CastToIdentifier(shok::ClassId id) override;

		virtual void Initialize() override;
		virtual void Destroy() override;
		virtual void Render(EGUIX::CCustomWidget* widget, const EGUIX::Rect* screenCoords) override;
		virtual bool HandleEvent(EGUIX::CCustomWidget* widget, BB::CEvent* ev, BB::CEvent* evAgain) override;

		static constexpr shok::ClassId Identifier = static_cast<shok::ClassId>(0x1011);
		static constexpr BB::SerializationData* SerializationData = nullptr;

		void* operator new(size_t s);
		void operator delete(void* p);

	private:
		bool Forward = false, Backward = false, Right = false, Left = false;
		bool RotateLeft = false, RotateRight = false, Up = false, Down = false;
		bool RotateUp = false, RotateDown = false;
		MouseStatus Status = MouseStatus::None;
		float LastTick = 0;
		int MouseStartX = 0, MouseStartY = 0;
		int MouseX = 0, MouseY = 0;

		static inline float MouseInverted(const EGUIX::CCustomWidget* cw) {
			return cw->UserVariable[1] ? 1.0f : -1.0f;
		}
		static inline int& CurrentSensitivity(EGUIX::CCustomWidget* cw) {
			return cw->UserVariable[0];
		}
		[[nodiscard]] inline int DefaultScrollSpeed() const {
			return IntegerUserVariable0;
		}

		static void ClampCamera(ERwTools::CRwCameraHandler* cam);
		static void ClampLookAt(ERwTools::CRwCameraHandler* cam);
	};

	class MiniMapOverlayWithCallbackCustomWidget : public GGUI::CMiniMapOverlayCustomWidget {
	public:
		[[nodiscard]] virtual shok::ClassId __stdcall GetClassIdentifier() const override;

		virtual bool HandleEvent(EGUIX::CCustomWidget* widget, BB::CEvent* evLocalCoords, BB::CEvent* evUnmodified) override;

		static constexpr shok::ClassId Identifier = static_cast<shok::ClassId>(0x1029);
		static constexpr BB::SerializationData* SerializationData = nullptr;

		void* operator new(size_t s);
		void operator delete(void* p);

		inline shok::String& FuncName() {
			return StringUserVariable[0];
		}
	};
}

template<>
class enum_is_flags<CppLogic::Mod::UI::TextInputCustomWidget::Event> : public std::true_type {};
template<>
inline auto CppLogic::GetIdManager<CppLogic::Mod::UI::TextInputCustomWidget::Event>() {
	return CppLogic::MagicEnum::EnumIdManager<CppLogic::Mod::UI::TextInputCustomWidget::Event>();
}

template<>
class enum_is_flags<CppLogic::Mod::UI::TextInputCustomWidget::Flag> : public std::true_type {};
template<>
inline auto CppLogic::GetIdManager<CppLogic::Mod::UI::TextInputCustomWidget::Flag>() {
	return CppLogic::MagicEnum::EnumIdManager<CppLogic::Mod::UI::TextInputCustomWidget::Flag>();
}
