# Custom code for this keyboard (loaded because zephyr/module.yml points here)
if(CONFIG_ZMK_RGB_UNDERGLOW AND NOT CONFIG_ZMK_RGB_UNDERGLOW_AUTO_OFF_IDLE AND NOT CONFIG_ZMK_SPLIT_ROLE_PERIPHERAL)
  target_sources(app PRIVATE src/rgb_idle_battery_only.c)
endif()
