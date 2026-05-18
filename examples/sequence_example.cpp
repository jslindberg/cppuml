namespace sample::flow {

struct Worker {
    int process(int value) const
    {
        return value + 1;
    }
};

struct Controller {
    Worker worker;

    int run(int seed) const
    {
        return worker.process(seed);
    }
};

int start(int seed)
{
    Controller controller;
    return controller.run(seed);
}

} // namespace sample::flow
