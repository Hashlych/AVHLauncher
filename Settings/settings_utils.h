#ifndef SETTINGS_UTILS_H
#define SETTINGS_UTILS_H

#include <QHBoxLayout>
#include <QLabel>
#include <QCheckBox>
#include <QComboBox>
#include <QSlider>
#include <QHash>

namespace SETTINGS {

enum REFS {
  // game:
  PLAYER_NAME,
  PRESS_SPACE,
  AUTOPAY_CREW,
  DRIVER_WARNINGS,
  RETROGRADE,
  PROGRADE,
  AUTOSAVE_BUILD,
  PAUSE_BUILD,
  SEND_CRASH,
  SEND_STATS,
  PAUSE_FOCUS,
  ENCY_POPUP,
  MISSION_ITEMS,
  // graphics:
  UI_COLOR,
  RESOLUTION,
  FULLSCREEN,
  SHADER_LVL,
  FOG_INTENSITY,
  FOG_QUALITY,
  PARTICULES_QUALITY,
  SHUTTLE_AMOUNT,
  BLOOM,
  REFLECTIONS,
  VSYNC,
  RETINA_MODE,
  BG_RESOLUTION_FACTOR,
  PLANET_RESOLUTION_FACTOR,
  PLAYER_SHADOWS,
  LARGE_OBJ_SHADOWS,
  INSTANCED_SHADOWS,
  SHADOW_RANGE,
  OWN_SHADOW_MAPSIZE,
  COMPLEX_SELF_SHADOWS,
  SOFT_SHADOWS,
  GLOBAL_SHADOW_MAPSIZE,
  GAMMA,
  AMBIANT_OCCLUSION,
  SLOW_RIFT_LIGHTNING,
  FPS_LIMIT,
  UI_SCALE,
  SHOW_FPS,
  SHOW_FPS_GRAPH,
  SUPER_SAMPLING,
  // sound:
  MASTER_VOL,
  MUSIC_VOL,
  EFFECT_VOL,
  UI_VOL,
  WEAPON_VOL,
  SILENCE_DURATION,
  MUTE_FOCUS_LOST,
  REVERB,
};

typedef struct S_CHECKBOX {
  QLabel *lb = nullptr;
  QCheckBox *fd = nullptr;
} S_CHECKBOX;

typedef struct S_COMBOBOX {
  QLabel *lb = nullptr;
  QComboBox *fd = nullptr;
} S_COMBOBOX;

typedef struct S_SLIDER {
  QHBoxLayout *lay = nullptr;
  QLabel *lb = nullptr, *lb_val = nullptr;
  QSlider *fd = nullptr;
} S_SLIDER;

typedef QHash<REFS,S_CHECKBOX>  CHB_Hash;
typedef QHash<REFS,S_COMBOBOX>  CBB_Hash;
typedef QHash<REFS,S_SLIDER>    SLD_Hash;

typedef CHB_Hash::iterator CHB_FieldsIterator;
typedef CBB_Hash::iterator CBB_FieldsIterator;
typedef SLD_Hash::iterator SLD_FieldsIterator;

typedef CHB_Hash::const_iterator CHB_FieldsConstIterator;
typedef CBB_Hash::const_iterator CBB_FieldsConstIterator;
typedef SLD_Hash::const_iterator SLD_FieldsConstIterator;

}

#endif // SETTINGS_UTILS_H
