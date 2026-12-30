#ifndef PAGE_GROUP_HPP
#define PAGE_GROUP_HPP

#include <cstddef>

#include "menu_icon_encoding.hpp"
#include "page.hpp"
#include "page_slot.hpp"
#include "parameter_id.hpp"
#include "track_parameter_id.hpp"
#include "ui_state_id.hpp"

class PageGroup {
 public:
  virtual ~PageGroup() = default;

  virtual std::size_t GetCount() const = 0;
  virtual Page& GetAt(std::size_t index) = 0;
};

template <std::size_t PageCount>
class FixedPageGroup : public PageGroup {
 public:
  template <typename... Pages>
  constexpr explicit FixedPageGroup(Pages... pages) : pages{pages...} {}

  std::size_t GetCount() const override { return pages.size(); }

  Page& GetAt(std::size_t index) { return pages[index]; }

 private:
  std::array<Page, PageCount> pages;
};

class NonePageGroup : public FixedPageGroup<1> {
 public:
  constexpr explicit NonePageGroup()
      : FixedPageGroup<1>(Page{
            PageSlot{},
            PageSlot{},
            PageSlot{},
            PageSlot{},
        }) {}
};

class HomePageGroup : public FixedPageGroup<1> {
 public:
  constexpr explicit HomePageGroup()
      : FixedPageGroup<1>(Page{
            PageSlot{},
            PageSlot{},
            PageSlot{},
            PageSlot{},
        }) {}
};

class SettingPageGroup : public FixedPageGroup<1> {
 public:
  SettingPageGroup()
      : FixedPageGroup<1>(Page{
            MenuSlot{MenuIconEncoding::SYSTEM,
                     UiStateMachine::Id::SYSTEM_SETTING, "SYSTEM\nSETTING"},
            PageSlot{},
            PageSlot{},
            PageSlot{},
        }) {}
};

class SystemSettingPageGroup : public FixedPageGroup<1> {
 public:
  SystemSettingPageGroup()
      : FixedPageGroup<1>(Page{
            ParameterSlot{
                ParameterRef{SystemParameterRef{
                    ParameterModel::Id::SYSTEM_SETTING_LCD_CONSTRAST}},
                "LCD Co-\nNTRAST"},
            ParameterSlot{
                ParameterRef{SystemParameterRef{
                    ParameterModel::Id::SYSTEM_SETTING_LCD_CONSTRAST}},
                "LCD Co-\nNTRAST"},
            PageSlot{},
            PageSlot{},
        }) {}
};

class FxTypePageGroup : public FixedPageGroup<1> {
 public:
  FxTypePageGroup()
      : FixedPageGroup<1>(
            Page{ParameterSlot{ParameterRef{FxParameterRef{
                                   Fx::ParameterId::FX_SYSTEM_SELECTED_FX}},
                               "TYPE"},
                 PageSlot{}, PageSlot{}, PageSlot{}}) {}
};

class NoneEditPageGroup : public FixedPageGroup<1> {
 public:
  NoneEditPageGroup()
      : FixedPageGroup<1>(Page{
            ParameterSlot{ParameterRef{FxParameterRef{
                              Fx::ParameterId::FX_SYSTEM_SELECTED_FX,
                          }},
                          "TYPE"},
            PageSlot{},
            PageSlot{},
            PageSlot{},
        }) {}
};

class LpfEditPageGroup : public FixedPageGroup<2> {
 public:
  LpfEditPageGroup()
      : FixedPageGroup<2>(
            Page{
                ParameterSlot{ParameterRef{FxParameterRef{
                                  Fx::ParameterId::FX_SYSTEM_SELECTED_FX,
                              }},
                              "TYPE"},
                ParameterSlot{ParameterRef{FxParameterRef{
                                  Fx::ParameterId::FX_LPF_RATE,
                              }},
                              "RATE"},
                ParameterSlot{ParameterRef{FxParameterRef{
                                  Fx::ParameterId::FX_LPF_DEPTH,
                              }},
                              "DEPTH"},
                ParameterSlot{ParameterRef{FxParameterRef{
                                  Fx::ParameterId::FX_LPF_RESONANCE,
                              }},
                              "RESONANCE"},
            },
            Page{
                ParameterSlot{ParameterRef{FxParameterRef{
                                  Fx::ParameterId::FX_LPF_CUTOFF,
                              }},
                              "CUTOFF"},
                PageSlot{},
                PageSlot{},
                PageSlot{},
            }) {}
};

/**
 * TODO:
 * 보여줄 트랙 정보
 * - 리버스
 * - 볼륨
 * - Pan
 * - 원샷모드
 * - Ifx, Tfx 적용
 * - 플레이모드(싱글, 멀티)
 * - 시작모드(즉시, 페이드인)
 * - 종료모드(즉시, 페이드아웃)
 * - measure
 * - 루프 싱크
 * - 템포 싱크
 */
class TrackEditPageGroup : public FixedPageGroup<3> {
 public:
  TrackEditPageGroup()
      : FixedPageGroup<3>(
            Page{
                ParameterSlot{ParameterRef{TrackParameterRef{
                                  Track::ParameterId::REVERSE}},
                              "REVERSE"},
                ParameterSlot{ParameterRef{TrackParameterRef{
                                  Track::ParameterId::PLAY_LEVEL}},
                              "PLAY\nLEVEL"},
                ParameterSlot{
                    ParameterRef{TrackParameterRef{Track::ParameterId::PAN}},
                    "PAN"},
                ParameterSlot{ParameterRef{TrackParameterRef{
                                  Track::ParameterId::ONE_SHOT}},
                              "ONE SHOT"},
            },
            Page{
                ParameterSlot{ParameterRef{TrackParameterRef{
                                  Track::ParameterId::APPLY_TFX}},
                              "TFX ON"},
                ParameterSlot{ParameterRef{TrackParameterRef{
                                  Track::ParameterId::PLAY_MODE}},
                              "PLAY\nMODE"},
                ParameterSlot{ParameterRef{TrackParameterRef{
                                  Track::ParameterId::START_MODE}},
                              "START\nMODE"},
                ParameterSlot{ParameterRef{TrackParameterRef{
                                  Track::ParameterId::STOP_MODE}},
                              "STOP\nMODE"},
            },
            Page{
                ParameterSlot{ParameterRef{TrackParameterRef{
                                  Track::ParameterId::MEASURE}},
                              "MEASURE"},
                ParameterSlot{ParameterRef{TrackParameterRef{
                                  Track::ParameterId::LOOP_SYNC}},
                              "LOOP\nSYNC"},
                ParameterSlot{ParameterRef{TrackParameterRef{
                                  Track::ParameterId::TEMPO_SYNC}},
                              "TEMPO\nSYNC"},
                ParameterSlot{
                    ParameterRef{TrackParameterRef{Track::ParameterId::NONE}},
                    "NONE"},
            }) {}
};

#endif
