#pragma once

#include <vector>
#include <string>
#include <string_view>
#include <fstream>

/**
 * @brief Класс для хранения и чтения лог-файла
 * 
 * LogBuffer загружает весь лог-файл в память и предоставляет
 * доступ к строкам через std::string_view, избегая копирования.
 */
class LogBuffer {
public:
    /**
     * @brief Конструктор по умолчанию
     */
    LogBuffer() = default;
    
    /**
     * @brief Деструктор
     */
    ~LogBuffer() = default;
    
    // Запрещаем копирование для безопасности
    LogBuffer(const LogBuffer&) = delete;
    LogBuffer& operator=(const LogBuffer&) = delete;
    
    // Разрешаем перемещение
    LogBuffer(LogBuffer&&) = default;
    LogBuffer& operator=(LogBuffer&&) = default;
    
    /**
     * @brief Загружает лог-файл в память
     * @param filename Путь к файлу лога
     * @return true если файл успешно загружен, false в противном случае
     */
    bool load(const std::string& path);
    
    /**
     * @brief Возвращает вектор строк лога как string_view
     * @return Константная ссылка на вектор строк
     */
    const std::vector<std::string_view>& lines() const { 
        return lines_; 
    }
    
    /**
     * @brief Возвращает размер загруженного буфера
     * @return Количество строк в логе
     */
    size_t size() const { 
        return lines_.size(); 
    }

private:
    std::string blob_;                          // Сырые данные файла
    std::vector<std::string_view> lines_;       // Представления строк
};