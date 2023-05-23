/*
** EPITECH PROJECT, 2023
** B-CCP-400-TLS-4-1-theplazza-mickael1.peireto
** File description:
** fakekitchen
*/

#ifndef FAKEKITCHEN_HPP_
#define FAKEKITCHEN_HPP_

#include <iostream>

class FakeKitchen {
    public:
        FakeKitchen(int id);
        ~FakeKitchen();
        void receive_message();
        void handle_message();
        void send_message();
        void run();

    protected:
    private:
        //Bool has to close
        bool has_to_close = false;

        //Kitchen id
        int id_;

        //Message received from the receiver
        std::string R_message_;
        //Message to send to the receiver
        std::string K_message_;

        //R_TO_K = receiver to kitchen
        char R_TO_K[9];
        //K_TO_R = kitchen to receiver
        char K_TO_R[9];
};


#endif
