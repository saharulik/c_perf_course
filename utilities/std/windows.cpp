#include <windows.h>
#include "library/log.h"

#include <fstream>
#include <filesystem>

// Platform stuff to do
namespace Iva {

        inline void log_error() {
#ifndef NDEBUG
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
                Iva::log_error("Failed to format error message");
                return;
            }
            Iva::log_error((LPCSTR)buffer_message);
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
            Iva::log_error("Failed to open a file");
            log_error();
            return false;
        }
        log_debug_info("File was open");
        return true;
    }

    inline bool get_size_of_file(const HANDLE handle, LARGE_INTEGER& file_size) {
        if (GetFileSizeEx(handle, &file_size) == 0) {
            Iva::log_error("Failed to get size of file");
            log_error();
            return false;
        }
        log_debug_info("Size of file was received");
        return true;
    }

    inline bool write_file_to_buffer(const HANDLE handle, int8_t& out_buffer, const size_t bytes_to_read) {
        LPDWORD bytes_readed{ NULL };
        if ((ReadFile(handle, &out_buffer, bytes_to_read, bytes_readed, NULL) != TRUE
            && *bytes_readed != 0)
            || GetLastError() != ERROR_SUCCESS
            ) /* Short-circuit evaluation rule is used */ {
            Iva::log_error("Failed to write file to buffer");
            log_error();
        }
        log_debug_info("File was written to buffer");
        return true;
    }

    inline bool get_file_buffer(const HANDLE handle, const size_t data_size, int8_t& out_buffer, size_t& out_size) {
        // Get file size
        LARGE_INTEGER size_file_handle;
        if (!get_size_of_file(handle, size_file_handle)) {
            return false;
        }

        if (static_cast<const size_t>(size_file_handle.QuadPart) > data_size) {
            Iva::log_error("File size is bigger than buffer for file");
            log_debug_info("File   size: ", size_file_handle.QuadPart);
            log_debug_info("Buffer size: ", data_size   );
            return false;
        }

        // Fill file buffer
        out_size = size_file_handle.QuadPart;
        return write_file_to_buffer(handle, out_buffer, size_file_handle.QuadPart);
    }

    inline bool read_file_buffer(const char& file_path, const size_t data_size, int8_t& out_buffer, size_t& out_size) {

        // Get handle of file
        HANDLE handle { NULL };
        if (!open_file(file_path, handle))
            return false;

        bool res = false;
        res = get_file_buffer(handle, data_size, out_buffer, out_size);
        CloseHandle(handle);
        return res;
    }

    bool get_file_content(const char& file_path, const size_t data_size, int8_t& data, size_t& size) {
        return read_file_buffer(file_path, data_size, data, size);
    }

    bool open_file(const char& file_path, std::ofstream& file_stream) {
        file_stream.open(&file_path, std::ios::trunc);
        if (!file_stream) {
            Iva::log_error("Get error while opened file");
            return false;
        }
        Iva::log_info("File was open successfully for writing");
        return true;
    }

    bool fill_file_buffer(std::ofstream& file_stream, const char& data, const size_t size) {
        file_stream.write(&data, size);

        if (file_stream.bad())
            Iva::log_error("I/O error while reading");
        else if (file_stream.fail())
            Iva::log_error("Non-integer data encountered");
        else
            return true;
        
        return false;
    }

    bool fill_file(const char& file_path, const char& data, const size_t size) {
        std::ofstream file_stream;

        // open file or create if needed
        if (!open_file(file_path, file_stream))
            return false;

        // fill file
        bool res {false};
        res = fill_file_buffer(file_stream, data, size);
        file_stream.close();
        return res;
    }

    std::string get_file_name(const char& file_path) {
        std::filesystem::path file_name(&file_path);
        return file_name.filename().string();
    }

} // Iva
