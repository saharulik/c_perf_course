
#ifndef PERFAWARE_LIBRARY_PLATFORM_H_   
#define PERFAWARE_LIBRARY_PLATFORM_H_

#ifdef WINDOWS

#include <windows.h>

#elif LINUX


#endif

// Platform stuff to do
namespace Iva::platform {

    using namespace log::debug;

    using size_buffer_type = int16_t;

    constexpr size_buffer_type max_size_buffer{ 2048 };
    size_buffer_type size_of_file_buffer{ 0 };
    int8_t file_buffer[max_size_buffer];

#ifdef WINDOWS

    namespace windows {

        inline void log_error() {
#ifdef DEBUG_INFO
            LPVOID buffer_message{ NULL };
            DWORD message_id{ GetLastError() };


            if (FormatMessage(
                FORMAT_MESSAGE_ALLOCATE_BUFFER |
                FORMAT_MESSAGE_FROM_SYSTEM |
                FORMAT_MESSAGE_IGNORE_INSERTS,
                NULL,
                message_id,
                0,
                (LPTSTR)&buffer_message,
                0,
                NULL) == 0) {
                std::cerr << "Failed to format error message\n";
                return;
            }
            std::cerr << (LPCSTR)buffer_message;
            LocalFree(buffer_message);
#endif // DEBUG_INFO
        }

        // constexpr was removed because INVALID_HANDLE_VALUE do reinterpret_cast after preprocessing
        // Anyway when using win api all functions is run-time but my code style require every 
        // function mark the constexpr
        // TODO (Ivan): Rewrite to async like CreateFileEx and anothers
        // because windows use it as newer version
        inline bool open_file(LPCSTR& file_path, HANDLE& handle) {
            handle = CreateFile(
                TEXT(file_path),
                GENERIC_READ,
                FILE_SHARE_READ,
                NULL,
                OPEN_EXISTING,
                FILE_ATTRIBUTE_NORMAL,
                NULL
            );
            if (handle == INVALID_HANDLE_VALUE) {
                std::cerr << "Failed to open a file\n";
                log_error();
                return false;
            }
            log_info("File was open");
            return true;
        }

        inline bool get_size_of_file(const HANDLE& handle, LARGE_INTEGER& file_size) {
            if (GetFileSizeEx(handle, &file_size) == 0) {
                std::cerr << "Failed to get size of file\n";
                log_error();
                return false;
            }
            log_info("Size of file was received");
            return true;
        }

        inline bool write_file_to_buffer(const HANDLE& handle, const DWORD& bytes_to_read) {
            LPDWORD bytes_readed{ NULL };
            if ((ReadFile(handle, file_buffer, bytes_to_read, bytes_readed, NULL) != TRUE
                && *bytes_readed != 0)
                || GetLastError() != ERROR_SUCCESS
                ) /* Short-circuit evaluation rule is used */ {
                std::cerr << "Failed to write file to buffer\n";
                log_error();
                return false;
            }
            log_info("File was written to buffer");
            return true;
        }

        bool fill_file_buffer(const char* file_path) {

            HANDLE handle{ NULL };
            if (!open_file(file_path, handle))
                return false;

            LARGE_INTEGER size_file_handle;
            if (!get_size_of_file(handle, size_file_handle))
                goto exit;

            log_info(size_file_handle.QuadPart > max_size_buffer, "Size of file is bigger than buffer size");

            if (write_file_to_buffer(handle, size_file_handle.QuadPart)) {
                CloseHandle(handle);
                size_of_file_buffer = size_file_handle.QuadPart;
                return true;
            }

        exit:
            CloseHandle(handle);
            return false;
        }

    } // windows

#endif // WINDOWS

#ifdef LINUX
    // using handle_type = int;
#include <sys/stat.h>


    namespace linux {



        constexpr void open_file(const char* file_path, int& file_descriptor) {

            file_descriptor = open(file_path, O_RDONLY);
            if (file_descriptor == -1) { // fail to open file desc
                perror("Failed to open file\n");
                abort();
            }
        }


    } // linux

#endif // LINUX

} // Iva::platform

#endif // PERFAWARE_LIBRARY_PLATFORM_H_
