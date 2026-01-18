//
// Created by Waleed Hussain on 5/27/2022.
//

#ifndef LAW_FIRM_CASE_MANAGEMENT_SYSTEM_EMAILFUNCTIONS_H
#define LAW_FIRM_CASE_MANAGEMENT_SYSTEM_EMAILFUNCTIONS_H

#include "../include-headers/include-std.h"
#include "Poco/Net/Net.h"
#include <Poco/Net/SecureSMTPClientSession.h>
#include "Poco/Net/StreamSocket.h"
#include <Poco/Net/MailMessage.h>
#include "Poco/Net/MailMessage.h"
#include "Poco/Net/MailRecipient.h"
#include "Poco/Net/SMTPClientSession.h"
#include "Poco/Net/NetException.h"
#include "Poco/Net/SecureSMTPClientSession.h"
#include "Poco/Net/InvalidCertificateHandler.h"
#include "Poco/Net/AcceptCertificateHandler.h"
#include "Poco/Net/SSLManager.h"
#include "Poco/Net/SecureStreamSocket.h"
#include "Poco/Net/MailRecipient.h"
#include "../database/DatabaseHandler.h"

using Poco::Net::InvalidCertificateHandler;
using Poco::Net::AcceptCertificateHandler;
using Poco::Net::Context;
using Poco::Net::SSLManager;
using Poco::Net::SecureStreamSocket;
using Poco::Net::SocketAddress;
using Poco::Net::SecureSMTPClientSession;
using Poco::Net::SMTPClientSession;
using Poco::SharedPtr;
using Poco::Net::MailMessage;
using Poco::Net::MailRecipient;
using namespace Poco::Net;

class EmailFunctions {
    string hostname;
    string sendersEmail;
    string password;
    string senderName;
    int port;

    MailMessage msg;
//    SecureSMTPClientSession mail;
//    StreamSocket socket;
public:
    EmailFunctions() {
        hostname = " ";
        sendersEmail = " ";
        password = " ";
        senderName = " ";
        port = 465; // default port for STARTTLS
    }

    void loadCredentials(DatabaseHandler *db); // association
    void sendEmail(const string &recipientEmail, const string &recipientName, const string &subject, const string &content);
    bool sendTestEmail(const string &recipientEmail);
    bool checkCredentialsOk(const string &testHostname, const string &testPassword, const string &testSendersEmail, const string &testSendersName, const int testPort, const string &receiversEmail);

};


#endif //LAW_FIRM_CASE_MANAGEMENT_SYSTEM_EMAILFUNCTIONS_H
