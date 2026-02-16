                                                                “End-to-End Modernization of a Legacy C++ Application:
                                                                Windows-to-Linux Migration, Testing, and Containerization”




A practical migration case study inspired by real enterprise PACS systems

Why Modernization Was Needed?
Legacy C++ application tightly coupled to Windows(Philips healthcare,Canadian Tire .. many more)
Built using Visual Studio project files (.vcxproj)
No Linux support
Difficult to scale or deploy in cloud environments


What is Modernization Objectives?
Make the application Linux-compatible
Preserve existing functionality
Introduce regression safety via testing
Prepare the service for containerized deployment


How End-to-End Migration Strategy implemented?
Phase 1: Build system migration (Windows → CMake)
Phase 2: Code portability fixes(linux compatibility)
Phase 3: Unit testing introduction(To check whether we conserve the behaviour)
Phase 4: Runtime validation(To check if there is any memory leak)
Phase 5: Containerization(To prevent rebuild)
Phase 6: Cloud readiness




Phase 1: Build System Migration(From Visual Studio to CMake)
Analyzed Windows-specific build configuration
Recreated build logic using CMake
Enabled Linux compilation using GCC/Clang
Identified Windows-only dependencies early


Phase 2: Windows → Linux Code Migration(Removing Platform Dependencies)
Replaced Win32 APIs with portable C++ alternatives
Migrated:
Sleep() → std::this_thread::sleep_for
SYSTEMTIME → std::chrono
Fixed filesystem and path issues
Ensured identical runtime behavior


Phase 3: Unit Testing for Migration Safety(Preventing Regressions During Migration)
Introduced GoogleTest framework(TDD AAA principle arrange act assert)
Added unit tests for core components
Integrated tests into CMake workflow
Used tests to validate functional parity


Phase 4: Runtime Validation on Linux(Catching Bugs Hidden in Legacy Code)
Used Valgrind for memory leak detection(valgrind --leak-check=full ./legacy_service)
Applied AddressSanitizer for runtime validation
Identified and fixed memory leaks
Improved runtime reliability before deployment


Phase 5: Containerization(Making the Service Deployment-Ready)
Created multi-stage Docker build
Separated build and runtime environments
Ensured reproducible builds
Enabled portability across environments


Key Learnings & Takeaways(What This Migration Taught Me)
Migration is incremental, not a rewrite
Testing and validation are non-negotiable
Linux exposes hidden issues in legacy systems
Containers simplify scaling and deployment


Conclusion(Modernization Outcome)
Successfully modernized a legacy C++ service
Achieved Linux compatibility and containerization
Built strong foundation for cloud deployment
Gained end-to-end migration understanding