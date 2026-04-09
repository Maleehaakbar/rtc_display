#include <zephyr/kernel.h>
#include <zephyr/drivers/display.h>
#include <lvgl.h>
#include <string.h>
#include <stdio.h>
#include <zephyr/drivers/rtc.h>
#include <zephyr/logging/log.h>

LOG_MODULE_REGISTER(main);

// Settings
static const int32_t sleep_time_ms = 50;        // Target 20 FPS

struct rtc_time get_tm;

const struct device *const rtc = DEVICE_DT_GET(DT_ALIAS(rtc));

static int set_date_time(const struct device *rtc)
{
	int ret = 0;
	struct rtc_time tm = {
		.tm_year = 2026 - 1900,
		.tm_mon = 11 - 1,
		.tm_mday = 17,
		.tm_hour = 1,
		.tm_min = 57,
		.tm_sec = 0,
	};

	ret = rtc_set_time(rtc, &tm);
	if (ret < 0) {
		LOG_INF("Cannot write date time: %d\n", ret);
		return ret;
	}
	return ret;
}

static int get_date_time(const struct device *rtc)
{
	int ret = 0;
	ret = rtc_get_time(rtc, &get_tm);
	if (ret < 0) {
		LOG_INF("Cannot read date time: %d\n", ret);
		return ret;
	}
	
	return ret;
}

int main(void)
{
    uint32_t count = 0;
    static char buf[20] = {0};
    const struct device *display;
    lv_obj_t *counter_label;
    int ret;
    

    // Initialize the display
    display = DEVICE_DT_GET(DT_CHOSEN(zephyr_display));
    if (!device_is_ready(display)) {
        LOG_INF("Error: display not ready\r\n");
        return 0;
    }

    if (!device_is_ready(rtc)) {
        LOG_INF("Error: rtc not ready\r\n");
        return 0;
    }

     k_sleep(K_MSEC(100));

    ret = display_blanking_off(display);

	if (ret < 0 && ret != -ENOSYS) {
		LOG_INF("Failed to turn blanking off (error %d)", ret);
		return 0;
	}
    
    // Create a dynamic label widget
    counter_label = lv_label_create(lv_scr_act());
    lv_obj_align(counter_label, LV_ALIGN_TOP_MID, 0, 5);
    
    lv_obj_set_style_text_color(counter_label, lv_color_white(), 0);
    lv_obj_set_style_bg_color(lv_screen_active(), lv_color_black(), 0);

    set_date_time(rtc);
    
    lv_timer_handler(); 

    // Do forever
    while (1) {

        // Update counter label every second
        count++;
        if ((count % (1000 / sleep_time_ms)) == 0) {
            get_date_time(rtc);
            sprintf(buf, "%02d:%02d:%02d",get_tm.tm_hour,get_tm.tm_min, get_tm.tm_sec);
            lv_label_set_text(counter_label, buf);
        }

        // Must be called periodically
        lv_timer_handler();

        // Sleep
        k_msleep(sleep_time_ms);
    }
}

/*replicate lvgl working and integrate rtc
add rtc in overlay
add rtc in main.c
add in lvgl*/



/*set date time
get date time

in main()
{
	check rtc device
	set date rtc_time

    how frequently should update /call get time in while(1)? TODO:create time callback

    get date time
    update label

}*/