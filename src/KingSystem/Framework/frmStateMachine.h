#pragma once

#include <basis/seadTypes.h>
#include "KingSystem/Utils/Thread/MessageReceiver.h"
#include "KingSystem/Utils/Thread/MessageReceiverAdapter.h"
#include "KingSystem/Utils/Thread/MessageTransceiverBase.h"
#include "KingSystem/Utils/Thread/MessageTransceiverCommon.h"

namespace ksys::frm {

/// Identifies a state. The functions take the object that owns the state machine.
class StateBase {
public:
    static const StateBase Invalid;

    constexpr explicit StateBase(s32 id, const char* name = nullptr) : mId(id), mName(name) {}
    virtual ~StateBase() = default;

    virtual s32 getId() const { return mId; }
    virtual const char* getName() const { return mName; }
    virtual void enter(void* owner) const {}
    virtual void run(void* owner) const {}
    virtual void leave(void* owner) const {}
    /// @return whether the message was handled.
    virtual bool receiveMessage(void* owner, const Message& message) const { return false; }
    virtual int receiveUnhandledMessage(void* owner, const Message& message) const { return 0; }
    virtual void receiveAck(void* owner, const MessageAck& ack) const {}

    bool isValid() const { return mId != -1; }

protected:
    static s32 makeId() { return ++sNumStates; }

    static s32 sNumStates;

    s32 mId;
    const char* mName;
};

/// A state whose functions are member functions of the owner.
template <typename T>
class State : public StateBase {
public:
    using Function = void (T::*)();
    using ReceiveMessageFunction = bool (T::*)(const Message& message);

    State(const char* name, Function enter, Function run, Function leave,
          ReceiveMessageFunction receive_message, const StateBase& original = Invalid)
        : StateBase(makeId(), name), mEnter(enter), mRun(run), mLeave(leave),
          mReceiveMessage(receive_message), mOriginal(&original) {}
    ~State() override = default;

    /// If this state overrides a state of a base class, both have the same ID.
    s32 getId() const override { return mOriginal->isValid() ? mOriginal->getId() : mId; }
    void enter(void* owner) const override { (static_cast<T*>(owner)->*mEnter)(); }
    void run(void* owner) const override { (static_cast<T*>(owner)->*mRun)(); }
    void leave(void* owner) const override { (static_cast<T*>(owner)->*mLeave)(); }
    bool receiveMessage(void* owner, const Message& message) const override {
        return (static_cast<T*>(owner)->*mReceiveMessage)(message);
    }
    int receiveUnhandledMessage(void* owner, const Message& message) const override { return 0; }
    void receiveAck(void* owner, const MessageAck& ack) const override {}

private:
    Function mEnter;
    Function mRun;
    Function mLeave;
    ReceiveMessageFunction mReceiveMessage;
    const StateBase* mOriginal;
};

/// A state that is being executed.
class IBoundState {
public:
    virtual ~IBoundState() = default;
    virtual const StateBase* getState() const = 0;
    virtual void enter() = 0;
    virtual void run() = 0;
    virtual void leave() = 0;
    /// @return the number of times the state was run since it was entered.
    virtual u32 getRunCount() const = 0;
    virtual bool receiveMessage(const Message& message) = 0;
    virtual int receiveUnhandledMessage(const Message& message) = 0;
    virtual void receiveAck(const MessageAck& ack) = 0;
};

template <typename T>
class BoundState : public IBoundState {
public:
    explicit BoundState(T* owner) : mOwner(owner) {}
    ~BoundState() override = default;

    const StateBase* getState() const override { return mState; }
    void enter() override {
        mRunCount = 0;
        mState->enter(mOwner);
    }
    void run() override {
        mState->run(mOwner);
        ++mRunCount;
    }
    void leave() override {
        mState->leave(mOwner);
        mState = nullptr;
        mRunCount = 0;
    }
    u32 getRunCount() const override { return mRunCount; }
    bool receiveMessage(const Message& message) override {
        return mState->receiveMessage(mOwner, message);
    }
    int receiveUnhandledMessage(const Message& message) override {
        return mState->receiveUnhandledMessage(mOwner, message);
    }
    void receiveAck(const MessageAck& ack) override { mState->receiveAck(mOwner, ack); }

    void setState(const StateBase& state) { mState = &state; }

private:
    T* mOwner;
    const StateBase* mState = nullptr;
    u32 mRunCount = 0;
};

class IStateFactory {
public:
    virtual ~IStateFactory() = default;
    virtual IBoundState* create(const StateBase& state) = 0;
    virtual void destroy(IBoundState** state) = 0;
};

/// Only one state can exist at the same time.
template <typename T>
class StateFactory : public IStateFactory {
public:
    explicit StateFactory(T* owner) : mState(owner) {}
    ~StateFactory() override = default;

    IBoundState* create(const StateBase& state) override {
        mState.setState(state);
        return &mState;
    }
    void destroy(IBoundState** state) override { *state = nullptr; }

private:
    BoundState<T> mState;
};

class StateMachineImpl {
public:
    StateMachineImpl(IStateFactory* factory, const StateBase& initial_state);
    ~StateMachineImpl() {
        mFactory->destroy(&mPrevState);
        mFactory->destroy(&mCurrentState);
    }

    const StateBase& getState() const;
    void run();
    void leaveState();
    void changeState(const StateBase& state);

    /// Enters a state without leaving the current state.
    void enterState(const StateBase& state) {
        mCurrentState = mFactory->create(state);
        mCurrentState->enter();
    }
    /// Enters the state that was requested.
    void enterNextState() {
        if (mNextState) {
            enterState(*mNextState);
            mNextState = nullptr;
        }
    }

    IBoundState* getCurrentState() const { return mCurrentState; }
    const StateBase& getPrevStateId() const { return *mPrevStateId; }

private:
    IStateFactory* mFactory;
    const StateBase* mNextState = nullptr;
    IBoundState* mCurrentState = nullptr;
    const StateBase* mPrevStateId = &StateBase::Invalid;
    IBoundState* mPrevState = nullptr;
};

template <typename T>
class StateMachineBase {
public:
    StateMachineBase(T* owner, const StateBase& initial_state)
        : mFactory(owner), mImpl(&mFactory, initial_state) {}
    virtual ~StateMachineBase() = default;

    virtual void enterNextState() { mImpl.enterNextState(); }
    virtual void enterState(const StateBase& state) { mImpl.enterState(state); }
    virtual void run() { mImpl.run(); }
    virtual void leaveState() { mImpl.leaveState(); }
    virtual void reenterState() { mImpl.getCurrentState()->enter(); }
    virtual void changeState(const StateBase& state) { mImpl.changeState(state); }
    virtual const StateBase& getState() const { return mImpl.getState(); }
    virtual const StateBase& getPrevState() const { return mImpl.getPrevStateId(); }
    virtual u32 getRunCount() const { return mImpl.getCurrentState()->getRunCount(); }
    virtual bool receiveMessage(const Message& message) {
        if (!mImpl.getCurrentState())
            mImpl.enterNextState();
        if (!mImpl.getCurrentState())
            return false;
        return mImpl.getCurrentState()->receiveMessage(message);
    }
    virtual int receiveUnhandledMessage(const Message& message) {
        if (!mImpl.getCurrentState())
            return 0;
        return mImpl.getCurrentState()->receiveUnhandledMessage(message);
    }
    virtual void receiveAck(const MessageAck& ack) {
        if (mImpl.getCurrentState())
            mImpl.getCurrentState()->receiveAck(ack);
    }

private:
    StateFactory<T> mFactory;
    StateMachineImpl mImpl;
};

template <typename T>
class StateMachine : public StateMachineBase<T> {
public:
    using StateMachineBase<T>::StateMachineBase;
    ~StateMachine() override = default;
};

/// Passes messages to the current state.
template <typename T>
class MessageReceivingStateMachine : public StateMachine<T>, public MessageReceiver {
public:
    MessageReceivingStateMachine(T* owner, const StateBase& initial_state)
        : StateMachine<T>(owner, initial_state) {}
    // NON_MATCHING: only the thunk (regalloc and scheduling)
    ~MessageReceivingStateMachine() override = default;

    void run() override { StateMachine<T>::run(); }

    int receive(const Message& message) override {
        if (StateMachine<T>::receiveMessage(message))
            return true;
        return StateMachine<T>::receiveUnhandledMessage(message);
    }
    void receive(const MessageAck& ack) override { StateMachine<T>::receiveAck(ack); }
};

/// A state machine that can send and receive messages.
template <typename T>
class StateMachineMessageTransceiver final : public MessageTransceiverBase {
public:
    StateMachineMessageTransceiver(T* owner, const StateBase& initial_state)
        : mStateMachine(owner, initial_state), mReceiver(&mStateMachine) {
        registerReceiver(mReceiver);
    }
    ~StateMachineMessageTransceiver() override {
        getDispatcher()->deregisterTransceiver(mReceiver);
    }

    bool sendMessage(const MesTransceiverId& dest, const MessageType& type, void* user_data,
                     bool ack) override {
        return sendMessageImpl(this, dest, type, user_data, ack);
    }
    bool sendMessageOnProcessingThread(const MesTransceiverId& dest, const MessageType& type,
                                       void* user_data, bool ack) override {
        return sendMessageOnProcessingThreadImpl(this, dest, type, user_data, ack);
    }
    bool sendMessage(IMessageBroker& broker, const MessageType& type, void* user_data,
                     bool ack) override {
        return sendMessageImpl(this, broker, type, user_data, ack);
    }
    bool sendMessageOnProcessingThread(IMessageBroker& broker, const MessageType& type,
                                       void* user_data, bool ack) override {
        return sendMessageOnProcessingThreadImpl(this, broker, type, user_data, ack);
    }
    MessageReceiverEx* getReceiver() override { return &mReceiver; }

    MessageReceivingStateMachine<T>& getStateMachine() { return mStateMachine; }

private:
    MessageReceivingStateMachine<T> mStateMachine;
    MessageReceiverAdapter mReceiver;
};

}  // namespace ksys::frm
