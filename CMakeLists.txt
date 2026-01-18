cmake_minimum_required(VERSION 3.16)
project(law_firm_case_management_system)

set(CMAKE_CXX_STANDARD 14)

add_executable(law_firm_case_management_system
        main.cpp
        config/config.cpp
        config/config.h
        include-headers/include-std.h
        database/DatabaseHandler.cpp
        database/DatabaseHandler.h
        database/DbCredentials.h
        user-management/user-menus/menus.cpp
        user-management/user-menus/menus.h
        user-management/user-functions/Clerk/ClerkFunctions.cpp
        user-management/user-functions/Clerk/ClerkFunctions.h
        include-headers/include-std.h
        database/DatabaseHandler.cpp
        database/DatabaseHandler.h
        database/DbCredentials.h
        login-system/loginSystem.cpp
        login-system/loginSystem.h
        case-file-management-system/CaseFile.h
        case-file-management-system/CaseFile.cpp
        user-management/user-functions/Manager/Manager.cpp
        user-management/user-functions/Manager/Manager.h
        user-management/user-functions/Admin/AdminFunctions.cpp
        user-management/user-functions/Admin/AdminFunctions.h
        user-management/user-functions/Receptionist/ReceptionistFunctions.cpp
        user-management/user-functions/Receptionist/ReceptionistFunctions.h
        case-file-management-system/caseFileAttributes.h
        user-management/user-functions/Lawyer/LawyerFunctions.cpp
        user-management/user-functions/Lawyer/LawyerFunctions.h
        email-system/EmailFunctions.cpp
        email-system/EmailFunctions.h
        Appointment_System/Appointment.h
        Appointment_System/Appointment.cpp
        include-headers/Date.h)


# mysql and mariadb library included for database
target_link_libraries(law_firm_case_management_system mysqlclient)

# poco components and libraries included
target_link_libraries(law_firm_case_management_system PocoNet PocoFoundation PocoNetSSL ssl)