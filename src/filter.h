/**
 * @file filter.h
 * @brief string filter
 * @author stefan@gruenzinger.at
 * @date 03.01.2026
 */

#ifndef FILTER_H_
#define FILTER_H_

void filter_video_available(char* str);
void trim_end(char* str);

// apply all filters
void filter(char* str);

#endif // FILTER_H_
