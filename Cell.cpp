enum State
{
    ToAdd,
    ToRemove,
    Idle
};

struct Cell
{
    bool Alive = false;
    State State = Idle;

    void SetToRemove()
    {
        State = ToRemove;
    }

    void SetToAdd()
    {
        State = ToAdd;
    }

    void Set(const bool alive)
    {
        State = Idle;
        Alive = alive;
    }

    void ApplyState()
    {
        if(State == ToAdd)
        {
            Set(true);
        }
        else if(State == ToRemove)
        {
            Set(false);
        }
    }
};