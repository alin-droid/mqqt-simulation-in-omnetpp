#include <omnetpp.h>
#include "MQTTClient.h"

using namespace omnetpp;

class TestNode : public cSimpleModule
{
  private:
    MQTTClient client;
    cMessage *sendMsg;

  protected:
    virtual void initialize() override
    {
        sendMsg = new cMessage("send");

        MQTTClient_create(&client,
                          "tcp://localhost:1883",
                          "omnet-client",
                          MQTTCLIENT_PERSISTENCE_NONE,
                          NULL);

        MQTTClient_connectOptions conn_opts = MQTTClient_connectOptions_initializer;
        MQTTClient_connect(client, &conn_opts);


        scheduleAt(simTime() + 1, sendMsg);
    }

    virtual void handleMessage(cMessage *msg) override
    {
        MQTTClient_message m = MQTTClient_message_initializer;
        m.payload = (void*)"Salut";
        m.payloadlen = 5;
        m.qos = 1;
        m.retained = 0;

        MQTTClient_deliveryToken token;

        MQTTClient_publishMessage(client, "test", &m, &token);
        MQTTClient_waitForCompletion(client, token, 2000);

        EV << "Mesaj trimis!\n";
    }

    virtual void finish() override
    {
        MQTTClient_disconnect(client, 1000);
        MQTTClient_destroy(&client);
        cancelAndDelete(sendMsg);
    }
};

Define_Module(TestNode);
