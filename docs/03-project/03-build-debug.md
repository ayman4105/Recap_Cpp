# Build, Linking & Debugging

## Manual build (current structure)
From Recap_Cpp/project:
```bash
g++ -std=c++17 -Wall -Wextra -Iinclude -Iinclude/sinks \
    main.cpp src/LogMessage.cpp src/sinks/ConsoleSinkImpl.cpp \
    -o telemetry
./telemetry
```

-I يضيف مسار البحث عن headers؛ لا يعمل compile لملفات cpp داخل المسار تلقائيًا.

```text
Preprocessing -> Compilation -> Assembly -> Linking
 .cpp + headers    source code   object.o    executable
```

## Error 1 — undefined reference
Observed after g++ main.cpp -o telemetry:

```text
undefined reference to ConsoleSinkImpl::write(LogMessage const&)
undefined reference to vtable for ConsoleSinkImpl
```
الـ declaration موجود لكن definition لم تدخل Linking، لأن ConsoleSinkImpl.cpp مش ضمن أمر build. vtable error في الحالة دي تابع للـ missing virtual function definition.

## Error 2 — file not found
```text
fatal error: src/LogMessage.cpp: No such file or directory
```
الملف لم يكن موجودًا بعد؛ راجع المسارات باستخدام find أو ls.

## Error 3 — multiple definition
```text
multiple definition of operator<<(std::ostream&, LogMessage const&)
```
تعريف non-inline للـ operator كان في Header وتم تضمينه في main.cpp وConsoleSinkImpl.cpp. كل translation unit أصبح فيه definition. الحل: declaration في .hpp، definition واحدة في .cpp. inline alternative صالح لو التعريف مستوفي ODR requirements.

#pragma once يمنع repeated inclusion داخل نفس translation unit، لكنه لا يمنع تعريفات متعددة عبر translation units.

## Error 4 — VS Code diagnostic
ظهر redefinition of operator<< من clang-tidy بعد نجاح g++ وظهور output. غالبًا diagnostic قديم، لكن مش مؤكد. احفظ الملفات، Developer: Reload Window، ولو استمر راجع الـ header/definition وeditor build configuration.

## CMake — after current checkpoint
الملف CMakeLists.txt موجود عند المستخدم، لكن لم نجهز أو نراجع محتواه بعد. الهدف القادم استبدال الأمر الطويل بـ configure/build commands مع include directories وsource targets.

## Git hygiene
لا ترفع telemetry executable أو build directory بشكل افتراضي. أضف ignore rules بعد مراجعة .gitignore الحالي، بدون استبداله عشوائيًا.
