
#ifndef PERFAWARE_LIBRARY_PLATFORM_H_   
#define PERFAWARE_LIBRARY_PLATFORM_H_

#ifdef WINDOWS

#include <windows.h>

#elif LINUX


#endif

// Platform stuff to do
namespace Iva::platform {

    using namespace log::debug;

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
        inline bool open_file(const char& file_path, HANDLE& handle) {
            handle = CreateFile(
                TEXT(&file_path),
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

        inline bool get_size_of_file(const HANDLE handle, LARGE_INTEGER& file_size) {
            if (GetFileSizeEx(handle, &file_size) == 0) {
                std::cerr << "Failed to get size of file\n";
                log_error();
                return false;
            }
            log_info("Size of file was received");
            return true;
        }

        inline bool write_file_to_buffer(const HANDLE handle, int8_t& out_buffer, const size_t bytes_to_read) {
            LPDWORD bytes_readed{ NULL };
            if ((ReadFile(handle, &out_buffer, bytes_to_read, bytes_readed, NULL) != TRUE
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

        inline bool get_file_buffer(const HANDLE handle, const size_t data_size, int8_t& out_buffer, size_t& out_size) {
            // Get file size
            LARGE_INTEGER size_file_handle;
            if (!get_size_of_file(handle, size_file_handle)) {
                return false;
            }

            if (static_cast<const size_t>(size_file_handle.QuadPart) > data_size) {
                std::cerr << "File size is bigger than buffer for file" << std::endl;
                log_info("File   size: ", size_file_handle.QuadPart);
                log_info("Buffer size: ", data_size   );
                return false;
            }

            // Fill file buffer
            out_size = size_file_handle.QuadPart;
            return write_file_to_buffer(handle, out_buffer, size_file_handle.QuadPart);
        }

        inline bool fill_file_buffer(const char& file_path, const size_t data_size, int8_t& out_buffer, size_t& out_size) {

            // Get handle of file
            HANDLE handle { NULL };
            if (!open_file(file_path, handle))
                return false;

            bool res = false;
            res = get_file_buffer(handle, data_size, out_buffer, out_size);
            CloseHandle(handle);
            return res;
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

    inline bool get_file(const char& file_path, const size_t data_size, int8_t& data, size_t& size) {
        return windows::fill_file_buffer(file_path, data_size, data, size);
    }

} // Iva::platform

#endif // PERFAWARE_LIBRARY_PLATFORM_H_
