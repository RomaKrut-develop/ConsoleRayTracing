@echo off
chcp 65001 > nul
setlocal enabledelayedexpansion

:menu
cls
echo ========================================
echo   ВЫБОР ФАЙЛА ДЛЯ КОМПИЛЯЦИИ (RayTracing)
echo ========================================
echo 1 - Анимация света (main_light_frame.cpp)
echo 2 - Отражения и пол (main_mirror_frame.cpp)
echo 3 - Выход
echo ========================================

set /p choice="Введите номер: "

if "%choice%"=="1" set "file=main_light_frame.cpp"
if "%choice%"=="2" set "file=main_mirror_frame.cpp"
if "%choice%"=="3" exit /b

if not exist %file% (
    echo.
    echo ОШИБКА: Файл %file% не найден в папке!
    pause
    goto menu
)

echo.
echo Компиляция %file%...
g++ %file% -o raytracer.exe -O3

if %errorlevel% equ 0 (
    echo Сборка успешна! Запуск...
    echo ----------------------------------------
    timeout /t 1 > nul
    raytracer.exe
) else (
    echo.
    echo ОШИБКА при компиляции. Проверьте код или наличие g++.
    pause
)
goto menu