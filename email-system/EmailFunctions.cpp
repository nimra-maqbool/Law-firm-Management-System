//
// Created by Waleed Hussain on 5/27/2022.
//

#include "EmailFunctions.h"

void EmailFunctions::loadCredentials(DatabaseHandler *db) {
    db->getEmailServerCredentials(hostname,sendersEmail,password,senderName,port);
}

void EmailFunctions::sendEmail(const string &recipientEmail, const string &recipientName, const string &subject,
                               const string &content) {

    // Credit to AttitudeMonger (https://github.com/AttitudeMonger) for his comment on the issue https://github.com/pocoproject/poco/issues/771
    // the following code was originally posted by AttitudeMonger and has been modified according to this software's needs
    MailMessage message;

    try {
        SharedPtr<InvalidCertificateHandler> pCert = new AcceptCertificateHandler(false);
        Context::Ptr pContext = new Poco::Net::Context(Context::CLIENT_USE, "", "", "", Context::VERIFY_NONE, 9, false,
                                                       "ALL:!ADH:!LOW:!EXP:!MD5:@STRENGTH");
        SSLManager::instance().initializeClient(nullptr, pCert, pContext);

        SecureStreamSocket pSSLSocket(pContext);
        pSSLSocket.connect(SocketAddress(hostname, port));
        SecureSMTPClientSession secure(pSSLSocket);

        secure.login();
        bool tlsStarted = secure.startTLS(pContext);
        secure.login(SMTPClientSession::AUTH_LOGIN, sendersEmail, password);

        message.setSender(sendersEmail);
        message.addRecipient(MailRecipient(MailRecipient::PRIMARY_RECIPIENT, recipientEmail));
        message.setSubject(subject);
        message.setContentType("text/plain; charset=UTF-8");
        message.setContent(content, MailMessage::ENCODING_8BIT);

        secure.sendMessage(message);
        secure.close();

    } catch (Poco::Net::SMTPException &e) {
        cout << e.code() << endl;
        cout << e.message() << endl;
        cout << e.what() << endl;
        cout << e.displayText().c_str() << endl;
    }
    catch (Poco::Net::NetException &e) {
        cout << e.code() << endl;
        cout << e.message() << endl;
        cout << e.what() << endl;
        cout << e.displayText().c_str() << endl;
    }
}

bool EmailFunctions::checkCredentialsOk(const string &testHostname, const string &testPassword,
                                   const string &testSendersEmail,
                                   const string &testSendersName, const int testPort, const string &receiversEmail) {
    bool allOk = false;
    hostname = testHostname;
    password = testPassword;
    sendersEmail = testSendersEmail;
    senderName = testSendersName;
    port = testPort;
    if (sendTestEmail(receiversEmail)){
        allOk = true;
    }
    return allOk;
}

bool EmailFunctions::sendTestEmail(const string &recipientEmail) {
    bool checkPassed = true;
    const string recipientName = "Test email";
    const string subject = "Testing email server credentials";
    const string content = "If you were able to receive this email that means that credentials are good and server is configure properly";
    // Credit to AttitudeMonger (https://github.com/AttitudeMonger) for his comment on the issue https://github.com/pocoproject/poco/issues/771
    // the following code was originally posted by AttitudeMonger and has been modified according to this software's needs
    MailMessage message;

    try {
        SharedPtr<InvalidCertificateHandler> pCert = new AcceptCertificateHandler(false);
        Context::Ptr pContext = new Poco::Net::Context(Context::CLIENT_USE, "", "", "", Context::VERIFY_NONE, 9, false,
                                                       "ALL:!ADH:!LOW:!EXP:!MD5:@STRENGTH");
        SSLManager::instance().initializeClient(nullptr, pCert, pContext);

        SecureStreamSocket pSSLSocket(pContext);
        pSSLSocket.connect(SocketAddress(hostname, port));
        SecureSMTPClientSession secure(pSSLSocket);

        secure.login();
        bool tlsStarted = secure.startTLS(pContext);
        secure.login(SMTPClientSession::AUTH_LOGIN, sendersEmail, password);

        message.setSender(sendersEmail);
        message.addRecipient(MailRecipient(MailRecipient::PRIMARY_RECIPIENT, recipientEmail));
        message.setSubject(subject);
        message.setContentType("text/plain; charset=UTF-8");
        message.setContent(content, MailMessage::ENCODING_8BIT);

        secure.sendMessage(message);
        secure.close();

    } catch (Poco::Net::SMTPException &e) {
        cout << e.code() << endl;
        cout << e.message() << endl;
        cout << e.what() << endl;
        cout << e.displayText().c_str() << endl;
        checkPassed = false;
    }
    catch (Poco::Net::NetException &e) {
        cout << e.code() << endl;
        cout << e.message() << endl;
        cout << e.what() << endl;
        cout << e.displayText().c_str() << endl;
        checkPassed = false;
    }
    return checkPassed;
}
