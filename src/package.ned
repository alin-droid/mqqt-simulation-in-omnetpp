package mqtt_simulation;

simple TestNode
{
    parameters:
        @display("i=block/cogwheel");
}

network testBiblioteca
{
    submodules:
        node: TestNode;
}