namespace sample::model {

struct Base {
    virtual ~Base() = default;
    virtual int compute(int value) const = 0;
};

struct Helper {
    int scale(int value) const
    {
        return value * 2;
    }
};

struct Engine : Base {
    Helper helper;

    int compute(int value) const override
    {
        return helper.scale(value);
    }
};

} // namespace sample::model
